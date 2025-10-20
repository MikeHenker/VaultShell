#include "../include/VaultShell.h"
#include <windows.h>
#include <shlobj.h>
#include <iostream>
#include <sstream>
#include <algorithm>
#include <filesystem>

namespace VaultShell {

// CommandParser implementation
CommandParser::ParsedCommand CommandParser::parse(const std::string& command_line) {
    ParsedCommand result;
    
    if (command_line.empty()) {
        return result;
    }
    
    // Tokenize the command line
    result.args = tokenize(command_line);
    
    // Check for background execution
    if (!result.args.empty() && result.args.back() == "&") {
        result.background = true;
        result.args.pop_back();
    }
    
    // Process redirections
    for (auto it = result.args.begin(); it != result.args.end();) {
        if (*it == ">") {
            if (++it != result.args.end()) {
                result.output_redirect = *it;
                result.append_output = false;
                it = result.args.erase(--it);
                it = result.args.erase(it);
            } else {
                break;
            }
        } else if (*it == ">>") {
            if (++it != result.args.end()) {
                result.output_redirect = *it;
                result.append_output = true;
                it = result.args.erase(--it);
                it = result.args.erase(it);
            } else {
                break;
            }
        } else if (*it == "<") {
            if (++it != result.args.end()) {
                result.input_redirect = *it;
                it = result.args.erase(--it);
                it = result.args.erase(it);
            } else {
                break;
            }
        } else {
            ++it;
        }
    }
    
    return result;
}

std::vector<std::string> CommandParser::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::stringstream ss(input);
    std::string token;
    bool in_quotes = false;
    char quote_char = '\0';
    
    for (size_t i = 0; i < input.length(); ++i) {
        char c = input[i];
        
        if (!in_quotes && (c == '"' || c == '\'')) {
            in_quotes = true;
            quote_char = c;
        } else if (in_quotes && c == quote_char) {
            in_quotes = false;
            quote_char = '\0';
        } else if (!in_quotes && std::isspace(c)) {
            if (!token.empty()) {
                tokens.push_back(token);
                token.clear();
            }
        } else {
            token += c;
        }
    }
    
    if (!token.empty()) {
        tokens.push_back(token);
    }
    
    return tokens;
}

std::string CommandParser::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }
    
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

// PluginManager implementation
PluginManager::PluginManager(Shell* shell) : shell_(shell) {}

PluginManager::~PluginManager() {
    // Unload all plugins
    for (auto& plugin : loaded_plugins_) {
        FreeLibrary(plugin.second);
    }
}

bool PluginManager::load_plugin(const std::string& plugin_path) {
    HMODULE plugin_handle = LoadLibraryA(plugin_path.c_str());
    if (!plugin_handle) {
        std::cerr << "Failed to load plugin: " << plugin_path << std::endl;
        return false;
    }
    
    // Get plugin initialization function
    typedef int(*PluginInitFunction)(void);
    PluginInitFunction init_func = (PluginInitFunction)GetProcAddress(plugin_handle, "plugin_init");
    
    if (!init_func) {
        std::cerr << "Plugin missing init function: " << plugin_path << std::endl;
        FreeLibrary(plugin_handle);
        return false;
    }
    
    // Get plugin command list function
    typedef const char*(*PluginGetCommandsFunction)(void);
    PluginGetCommandsFunction get_commands_func = (PluginGetCommandsFunction)GetProcAddress(plugin_handle, "plugin_get_commands");
    
    if (!get_commands_func) {
        std::cerr << "Plugin missing get_commands function: " << plugin_path << std::endl;
        FreeLibrary(plugin_handle);
        return false;
    }
    
    // Initialize plugin
    if (init_func() != 0) {
        std::cerr << "Plugin initialization failed: " << plugin_path << std::endl;
        FreeLibrary(plugin_handle);
        return false;
    }
    
    // Get command list
    const char* commands_str = get_commands_func();
    if (!commands_str) {
        std::cerr << "Plugin returned no commands: " << plugin_path << std::endl;
        FreeLibrary(plugin_handle);
        return false;
    }
    
    // Parse command list (comma-separated)
    std::string commands(commands_str);
    std::stringstream ss(commands);
    std::string command;
    
    while (std::getline(ss, command, ',')) {
        command = CommandParser::trim(command);
        if (!command.empty()) {
            // Get command function
            PluginCommandFunction cmd_func = (PluginCommandFunction)GetProcAddress(plugin_handle, command.c_str());
            if (cmd_func) {
                plugin_commands_[command] = cmd_func;
                std::cout << "Loaded plugin command: " << command << std::endl;
            }
        }
    }
    
    std::filesystem::path plugin_file_path(plugin_path);
    std::string plugin_name = plugin_file_path.stem().string();
    loaded_plugins_[plugin_name] = plugin_handle;
    
    return true;
}

void PluginManager::unload_plugin(const std::string& plugin_name) {
    auto it = loaded_plugins_.find(plugin_name);
    if (it != loaded_plugins_.end()) {
        FreeLibrary(it->second);
        loaded_plugins_.erase(it);
        
        // Remove commands from this plugin
        for (auto cmd_it = plugin_commands_.begin(); cmd_it != plugin_commands_.end();) {
            // This is a simplified approach - in a real implementation,
            // you'd track which commands belong to which plugin
            ++cmd_it;
        }
    }
}

void PluginManager::reload_plugins() {
    // Unload all plugins
    for (auto& plugin : loaded_plugins_) {
        FreeLibrary(plugin.second);
    }
    loaded_plugins_.clear();
    plugin_commands_.clear();
    
    // Reload plugins
    scan_and_load_plugins();
}

bool PluginManager::execute_plugin_command(const std::string& command, const std::vector<std::string>& args) {
    auto it = plugin_commands_.find(command);
    if (it == plugin_commands_.end()) {
        return false;
    }
    
    // Convert args to C-style arguments
    std::vector<char*> argv;
    argv.push_back(const_cast<char*>(command.c_str()));
    
    for (const auto& arg : args) {
        argv.push_back(const_cast<char*>(arg.c_str()));
    }
    
    int argc = static_cast<int>(argv.size());
    return it->second(argc, argv.data()) == 0;
}

std::vector<std::string> PluginManager::get_plugin_commands() const {
    std::vector<std::string> commands;
    for (const auto& cmd : plugin_commands_) {
        commands.push_back(cmd.first);
    }
    return commands;
}

void PluginManager::scan_and_load_plugins() {
    std::vector<std::string> plugin_directories = {
        Utils::get_config_directory() + "\\plugins",
        Utils::get_executable_directory() + "\\plugins",
        "C:\\Program Files\\VaultShell\\plugins"
    };
    
    for (const auto& plugin_dir : plugin_directories) {
        if (std::filesystem::exists(plugin_dir)) {
            for (const auto& entry : std::filesystem::directory_iterator(plugin_dir)) {
                if (entry.is_regular_file() && entry.path().extension() == ".dll") {
                    // Check if it's a .vsh plugin (by having .vsh in the name or metadata)
                    std::string filename = entry.path().filename().string();
                    if (filename.find("vsh") != std::string::npos || filename.find("plugin") != std::string::npos) {
                        load_plugin(entry.path().string());
                    }
                }
            }
        }
    }
}

// Utils namespace implementation
namespace Utils {

std::string get_current_time() {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    std::stringstream ss;
    ss << std::put_time(&tm, "%H:%M:%S");
    return ss.str();
}

std::string get_current_date() {
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    std::stringstream ss;
    ss << std::put_time(&tm, "%Y-%m-%d");
    return ss.str();
}

std::string get_executable_directory() {
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    std::filesystem::path exe_path(path);
    return exe_path.parent_path().string();
}

std::string get_config_directory() {
    char path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_APPDATA, NULL, 0, path))) {
        return std::string(path) + "\\VaultShell";
    }
    return get_executable_directory() + "\\config";
}

bool file_exists(const std::string& filename) {
    return std::filesystem::exists(filename);
}

bool create_directory_if_not_exists(const std::string& path) {
    try {
        return std::filesystem::create_directories(path);
    } catch (const std::exception&) {
        return false;
    }
}

std::vector<std::string> list_files_in_directory(const std::string& path, const std::string& extension) {
    std::vector<std::string> files;
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if (entry.is_regular_file()) {
                std::string filename = entry.path().filename().string();
                if (extension.empty() || entry.path().extension() == extension) {
                    files.push_back(filename);
                }
            }
        }
    } catch (const std::exception&) {
        // Directory doesn't exist or no access
    }
    
    return files;
}

void set_console_color(int color) {
    HANDLE console_handle = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(console_handle, color);
}

void reset_console_color() {
    set_console_color(Constants::COLOR_DEFAULT);
}

} // namespace Utils

} // namespace VaultShell