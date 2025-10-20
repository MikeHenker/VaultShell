#include "../include/VaultShell.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <filesystem>
#include <ctime>
#include <iomanip>
#include <regex>

namespace VaultShell {

Shell::Shell() : version_(Constants::VERSION), prompt_(Constants::DEFAULT_PROMPT) {
    // Get current directory
    char buffer[MAX_PATH];
    GetCurrentDirectoryA(MAX_PATH, buffer);
    current_directory_ = std::string(buffer);
    
    // Initialize components
    parser_ = std::make_unique<CommandParser>();
    plugin_manager_ = std::make_unique<PluginManager>(this);
    
    // Initialize built-in commands
    initialize_builtin_commands();
    
    // Load configuration and plugins
    load_config();
    plugin_manager_->scan_and_load_plugins();
}

Shell::~Shell() {
    save_config();
}

void Shell::initialize_builtin_commands() {
    builtin_commands_["cd"] = [this](const std::vector<std::string>& args) { return cmd_cd(args); };
    builtin_commands_["ls"] = [this](const std::vector<std::string>& args) { return cmd_ls(args); };
    builtin_commands_["dir"] = [this](const std::vector<std::string>& args) { return cmd_dir(args); };
    builtin_commands_["pwd"] = [this](const std::vector<std::string>& args) { return cmd_pwd(args); };
    builtin_commands_["echo"] = [this](const std::vector<std::string>& args) { return cmd_echo(args); };
    builtin_commands_["set"] = [this](const std::vector<std::string>& args) { return cmd_set(args); };
    builtin_commands_["get"] = [this](const std::vector<std::string>& args) { return cmd_get(args); };
    builtin_commands_["unset"] = [this](const std::vector<std::string>& args) { return cmd_unset(args); };
    builtin_commands_["alias"] = [this](const std::vector<std::string>& args) { return cmd_alias(args); };
    builtin_commands_["unalias"] = [this](const std::vector<std::string>& args) { return cmd_unalias(args); };
    builtin_commands_["history"] = [this](const std::vector<std::string>& args) { return cmd_history(args); };
    builtin_commands_["clear"] = [this](const std::vector<std::string>& args) { return cmd_clear(args); };
    builtin_commands_["cls"] = [this](const std::vector<std::string>& args) { return cmd_cls(args); };
    builtin_commands_["exit"] = [this](const std::vector<std::string>& args) { return cmd_exit(args); };
    builtin_commands_["quit"] = [this](const std::vector<std::string>& args) { return cmd_quit(args); };
    builtin_commands_["help"] = [this](const std::vector<std::string>& args) { return cmd_help(args); };
    builtin_commands_["version"] = [this](const std::vector<std::string>& args) { return cmd_version(args); };
    builtin_commands_["reload"] = [this](const std::vector<std::string>& args) { return cmd_reload(args); };
    builtin_commands_["install"] = [this](const std::vector<std::string>& args) { return cmd_install(args); };
    builtin_commands_["plugins"] = [this](const std::vector<std::string>& args) { return cmd_plugins(args); };
    builtin_commands_["which"] = [this](const std::vector<std::string>& args) { return cmd_which(args); };
    builtin_commands_["export"] = [this](const std::vector<std::string>& args) { return cmd_export(args); };
    builtin_commands_["time"] = [this](const std::vector<std::string>& args) { return cmd_time(args); };
    builtin_commands_["date"] = [this](const std::vector<std::string>& args) { return cmd_date(args); };
}

void Shell::run() {
    Utils::set_console_color(Constants::COLOR_INFO);
    std::cout << "VaultShell " << version_ << " - The Extensible Terminal" << std::endl;
    std::cout << "Type 'help' for available commands" << std::endl;
    Utils::reset_console_color();
    
    std::string input;
    while (true) {
        std::cout << prompt_;
        if (!std::getline(std::cin, input)) {
            break; // EOF
        }
        
        input = CommandParser::trim(input);
        if (input.empty()) {
            continue;
        }
        
        add_to_history(input);
        execute_command(input);
    }
}

int Shell::execute_command(const std::string& command_line) {
    try {
        std::string expanded = expand_variables(command_line);
        auto parsed = CommandParser::parse(expanded);
        
        if (parsed.args.empty()) {
            return 0;
        }
        
        std::string command = parsed.args[0];
        std::vector<std::string> args(parsed.args.begin() + 1, parsed.args.end());
        
        // Check for alias
        auto alias_it = aliases_.find(command);
        if (alias_it != aliases_.end()) {
            return execute_command(alias_it->second + " " + 
                std::accumulate(args.begin(), args.end(), std::string(),
                    [](const std::string& a, const std::string& b) {
                        return a.empty() ? b : a + " " + b;
                    }));
        }
        
        // Check built-in commands
        auto builtin_it = builtin_commands_.find(command);
        if (builtin_it != builtin_commands_.end()) {
            return builtin_it->second(args);
        }
        
        // Check plugin commands
        if (plugin_manager_->execute_plugin_command(command, args)) {
            return 0;
        }
        
        // Execute external command
        return execute_external_command(parsed.args);
        
    } catch (const std::exception& e) {
        Utils::set_console_color(Constants::COLOR_ERROR);
        std::cerr << "Error: " << e.what() << std::endl;
        Utils::reset_console_color();
        return 1;
    }
}

std::string Shell::get_variable(const std::string& name) const {
    auto it = variables_.find(name);
    if (it != variables_.end()) {
        return it->second;
    }
    
    // Check environment variables
    char* env_var = getenv(name.c_str());
    return env_var ? std::string(env_var) : "";
}

std::string Shell::expand_variables(const std::string& input) {
    std::string result = input;
    std::regex var_regex(R"(\$\{([^}]+)\}|\$([A-Za-z_][A-Za-z0-9_]*))");
    
    std::sregex_iterator begin(input.begin(), input.end(), var_regex);
    std::sregex_iterator end;
    
    for (auto it = begin; it != end; ++it) {
        std::smatch match = *it;
        std::string var_name = match[1].matched ? match[1].str() : match[2].str();
        std::string var_value = get_variable(var_name);
        result = std::regex_replace(result, std::regex(std::regex_replace(match.str(), std::regex(R"([\[\]{}()*+?.\\^$|])"), R"(\$&)")), var_value);
    }
    
    return result;
}

int Shell::execute_external_command(const std::vector<std::string>& args) {
    if (args.empty()) return 1;
    
    // Build command string
    std::string command_str;
    for (size_t i = 0; i < args.size(); ++i) {
        if (i > 0) command_str += " ";
        if (args[i].find(' ') != std::string::npos) {
            command_str += "\"" + args[i] + "\"";
        } else {
            command_str += args[i];
        }
    }
    
    // Execute using Windows system command
    PROCESS_INFORMATION pi;
    STARTUPINFOA si;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));
    
    // Create the child process
    BOOL success = CreateProcessA(
        NULL,                           // No module name (use command line)
        const_cast<char*>(command_str.c_str()), // Command line
        NULL,                           // Process handle not inheritable
        NULL,                           // Thread handle not inheritable
        FALSE,                          // Set handle inheritance to FALSE
        0,                              // No creation flags
        NULL,                           // Use parent's environment block
        current_directory_.c_str(),     // Use current directory
        &si,                            // Pointer to STARTUPINFO structure
        &pi                             // Pointer to PROCESS_INFORMATION structure
    );
    
    if (!success) {
        Utils::set_console_color(Constants::COLOR_ERROR);
        std::cerr << "Command not found: " << args[0] << std::endl;
        Utils::reset_console_color();
        return 127;
    }
    
    // Wait until child process exits
    WaitForSingleObject(pi.hProcess, INFINITE);
    
    // Get exit code
    DWORD exit_code;
    GetExitCodeProcess(pi.hProcess, &exit_code);
    
    // Close process and thread handles
    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
    
    return static_cast<int>(exit_code);
}

void Shell::load_config() {
    std::string config_path = Utils::get_config_directory() + "\\" + Constants::CONFIG_FILE;
    std::ifstream config_file(config_path);
    
    if (!config_file.is_open()) {
        return; // No config file, use defaults
    }
    
    std::string line;
    while (std::getline(config_file, line)) {
        line = CommandParser::trim(line);
        if (line.empty() || line[0] == '#') {
            continue; // Skip empty lines and comments
        }
        
        auto pos = line.find('=');
        if (pos != std::string::npos) {
            std::string key = CommandParser::trim(line.substr(0, pos));
            std::string value = CommandParser::trim(line.substr(pos + 1));
            
            if (key == "prompt") {
                prompt_ = value;
            } else if (key.substr(0, 5) == "alias") {
                auto space_pos = key.find(' ');
                if (space_pos != std::string::npos) {
                    std::string alias_name = key.substr(space_pos + 1);
                    aliases_[alias_name] = value;
                }
            } else if (key.substr(0, 3) == "var") {
                auto space_pos = key.find(' ');
                if (space_pos != std::string::npos) {
                    std::string var_name = key.substr(space_pos + 1);
                    variables_[var_name] = value;
                }
            }
        }
    }
}

void Shell::save_config() {
    std::string config_dir = Utils::get_config_directory();
    Utils::create_directory_if_not_exists(config_dir);
    
    std::string config_path = config_dir + "\\" + Constants::CONFIG_FILE;
    std::ofstream config_file(config_path);
    
    if (!config_file.is_open()) {
        return;
    }
    
    config_file << "# VaultShell Configuration File" << std::endl;
    config_file << "prompt=" << prompt_ << std::endl;
    
    for (const auto& alias : aliases_) {
        config_file << "alias " << alias.first << "=" << alias.second << std::endl;
    }
    
    for (const auto& var : variables_) {
        config_file << "var " << var.first << "=" << var.second << std::endl;
    }
}

// Built-in command implementations
int Shell::cmd_cd(const std::vector<std::string>& args) {
    std::string path = args.empty() ? Utils::get_config_directory() : args[0];
    
    if (SetCurrentDirectoryA(path.c_str())) {
        char buffer[MAX_PATH];
        GetCurrentDirectoryA(MAX_PATH, buffer);
        current_directory_ = std::string(buffer);
        return 0;
    } else {
        Utils::set_console_color(Constants::COLOR_ERROR);
        std::cerr << "cd: cannot change directory to '" << path << "'" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
}

int Shell::cmd_ls(const std::vector<std::string>& args) {
    std::string path = args.empty() ? "." : args[0];
    
    try {
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if (entry.is_directory()) {
                Utils::set_console_color(Constants::COLOR_INFO);
                std::cout << "📁 ";
            } else {
                Utils::set_console_color(Constants::COLOR_DEFAULT);
                std::cout << "📄 ";
            }
            std::cout << entry.path().filename().string() << std::endl;
            Utils::reset_console_color();
        }
        return 0;
    } catch (const std::exception& e) {
        Utils::set_console_color(Constants::COLOR_ERROR);
        std::cerr << "ls: " << e.what() << std::endl;
        Utils::reset_console_color();
        return 1;
    }
}

int Shell::cmd_dir(const std::vector<std::string>& args) {
    return cmd_ls(args); // Same as ls on Windows
}

int Shell::cmd_pwd(const std::vector<std::string>& args) {
    std::cout << current_directory_ << std::endl;
    return 0;
}

int Shell::cmd_echo(const std::vector<std::string>& args) {
    for (size_t i = 0; i < args.size(); ++i) {
        if (i > 0) std::cout << " ";
        std::cout << args[i];
    }
    std::cout << std::endl;
    return 0;
}

int Shell::cmd_set(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: set VARIABLE VALUE" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    variables_[args[0]] = args[1];
    return 0;
}

int Shell::cmd_get(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: get VARIABLE" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    std::cout << get_variable(args[0]) << std::endl;
    return 0;
}

int Shell::cmd_unset(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: unset VARIABLE" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    variables_.erase(args[0]);
    return 0;
}

int Shell::cmd_alias(const std::vector<std::string>& args) {
    if (args.empty()) {
        for (const auto& alias : aliases_) {
            std::cout << alias.first << "='" << alias.second << "'" << std::endl;
        }
        return 0;
    }
    
    if (args.size() != 2) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: alias [NAME COMMAND]" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    aliases_[args[0]] = args[1];
    return 0;
}

int Shell::cmd_unalias(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: unalias NAME" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    aliases_.erase(args[0]);
    return 0;
}

int Shell::cmd_history(const std::vector<std::string>& args) {
    for (size_t i = 0; i < history_.size(); ++i) {
        std::cout << std::setw(4) << (i + 1) << "  " << history_[i] << std::endl;
    }
    return 0;
}

int Shell::cmd_clear(const std::vector<std::string>& args) {
    system("cls");
    return 0;
}

int Shell::cmd_cls(const std::vector<std::string>& args) {
    return cmd_clear(args);
}

int Shell::cmd_exit(const std::vector<std::string>& args) {
    int exit_code = args.empty() ? 0 : std::stoi(args[0]);
    save_config();
    std::exit(exit_code);
}

int Shell::cmd_quit(const std::vector<std::string>& args) {
    return cmd_exit(args);
}

int Shell::cmd_help(const std::vector<std::string>& args) {
    Utils::set_console_color(Constants::COLOR_INFO);
    std::cout << "VaultShell - Extensible Terminal" << std::endl;
    std::cout << "Built-in commands:" << std::endl;
    Utils::reset_console_color();
    
    for (const auto& cmd : builtin_commands_) {
        std::cout << "  " << cmd.first << std::endl;
    }
    
    auto plugin_commands = plugin_manager_->get_plugin_commands();
    if (!plugin_commands.empty()) {
        Utils::set_console_color(Constants::COLOR_SUCCESS);
        std::cout << "Plugin commands:" << std::endl;
        Utils::reset_console_color();
        for (const auto& cmd : plugin_commands) {
            std::cout << "  " << cmd << std::endl;
        }
    }
    
    return 0;
}

int Shell::cmd_version(const std::vector<std::string>& args) {
    Utils::set_console_color(Constants::COLOR_INFO);
    std::cout << "VaultShell version " << version_ << std::endl;
    Utils::reset_console_color();
    return 0;
}

int Shell::cmd_reload(const std::vector<std::string>& args) {
    Utils::set_console_color(Constants::COLOR_WARNING);
    std::cout << "Reloading plugins..." << std::endl;
    Utils::reset_console_color();
    
    plugin_manager_->reload_plugins();
    
    Utils::set_console_color(Constants::COLOR_SUCCESS);
    std::cout << "Plugins reloaded." << std::endl;
    Utils::reset_console_color();
    return 0;
}

int Shell::cmd_install(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: install PLUGIN_FILE.vsh" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    std::string plugin_file = args[0];
    if (!Utils::file_exists(plugin_file)) {
        Utils::set_console_color(Constants::COLOR_ERROR);
        std::cout << "Plugin file not found: " << plugin_file << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    // Copy to plugins directory
    std::string plugins_dir = Utils::get_config_directory() + "\\plugins";
    Utils::create_directory_if_not_exists(plugins_dir);
    
    std::filesystem::path source(plugin_file);
    std::filesystem::path target(plugins_dir + "\\" + source.filename().string());
    
    try {
        std::filesystem::copy_file(source, target, std::filesystem::copy_options::overwrite_existing);
        Utils::set_console_color(Constants::COLOR_SUCCESS);
        std::cout << "Plugin installed: " << source.filename().string() << std::endl;
        Utils::reset_console_color();
        
        // Reload plugins
        cmd_reload({});
        return 0;
    } catch (const std::exception& e) {
        Utils::set_console_color(Constants::COLOR_ERROR);
        std::cout << "Failed to install plugin: " << e.what() << std::endl;
        Utils::reset_console_color();
        return 1;
    }
}

int Shell::cmd_plugins(const std::vector<std::string>& args) {
    auto plugin_commands = plugin_manager_->get_plugin_commands();
    if (plugin_commands.empty()) {
        std::cout << "No plugins loaded." << std::endl;
    } else {
        Utils::set_console_color(Constants::COLOR_INFO);
        std::cout << "Loaded plugins:" << std::endl;
        Utils::reset_console_color();
        for (const auto& cmd : plugin_commands) {
            std::cout << "  " << cmd << std::endl;
        }
    }
    return 0;
}

int Shell::cmd_which(const std::vector<std::string>& args) {
    if (args.size() != 1) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: which COMMAND" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    std::string command = args[0];
    
    if (builtin_commands_.find(command) != builtin_commands_.end()) {
        std::cout << command << ": built-in command" << std::endl;
        return 0;
    }
    
    auto plugin_commands = plugin_manager_->get_plugin_commands();
    if (std::find(plugin_commands.begin(), plugin_commands.end(), command) != plugin_commands.end()) {
        std::cout << command << ": plugin command" << std::endl;
        return 0;
    }
    
    // Check PATH for executable
    char* path_env = getenv("PATH");
    if (path_env) {
        std::string path_str(path_env);
        std::stringstream ss(path_str);
        std::string path;
        
        while (std::getline(ss, path, ';')) {
            std::string exe_path = path + "\\" + command + ".exe";
            if (Utils::file_exists(exe_path)) {
                std::cout << exe_path << std::endl;
                return 0;
            }
        }
    }
    
    Utils::set_console_color(Constants::COLOR_ERROR);
    std::cout << command << ": command not found" << std::endl;
    Utils::reset_console_color();
    return 1;
}

int Shell::cmd_export(const std::vector<std::string>& args) {
    if (args.size() != 2) {
        Utils::set_console_color(Constants::COLOR_WARNING);
        std::cout << "Usage: export VARIABLE VALUE" << std::endl;
        Utils::reset_console_color();
        return 1;
    }
    
    std::string env_string = args[0] + "=" + args[1];
    return _putenv(env_string.c_str());
}

int Shell::cmd_time(const std::vector<std::string>& args) {
    std::cout << Utils::get_current_time() << std::endl;
    return 0;
}

int Shell::cmd_date(const std::vector<std::string>& args) {
    std::cout << Utils::get_current_date() << std::endl;
    return 0;
}

} // namespace VaultShell