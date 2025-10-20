#pragma once

#include <string>
#include <vector>
#include <map>
#include <memory>
#include <functional>
#include <windows.h>

namespace VaultShell {
    
    // Forward declarations
    class CommandParser;
    class PluginManager;
    
    // Command function signature
    using CommandFunction = std::function<int(const std::vector<std::string>&)>;
    
    // Plugin command signature
    using PluginCommandFunction = int(*)(int argc, char* argv[]);
    
    class Shell {
    private:
        std::string version_;
        std::string prompt_;
        std::string current_directory_;
        std::map<std::string, std::string> variables_;
        std::map<std::string, std::string> aliases_;
        std::map<std::string, CommandFunction> builtin_commands_;
        std::vector<std::string> history_;
        std::unique_ptr<CommandParser> parser_;
        std::unique_ptr<PluginManager> plugin_manager_;
        
        // Built-in command implementations
        int cmd_cd(const std::vector<std::string>& args);
        int cmd_ls(const std::vector<std::string>& args);
        int cmd_dir(const std::vector<std::string>& args);
        int cmd_pwd(const std::vector<std::string>& args);
        int cmd_echo(const std::vector<std::string>& args);
        int cmd_set(const std::vector<std::string>& args);
        int cmd_get(const std::vector<std::string>& args);
        int cmd_unset(const std::vector<std::string>& args);
        int cmd_alias(const std::vector<std::string>& args);
        int cmd_unalias(const std::vector<std::string>& args);
        int cmd_history(const std::vector<std::string>& args);
        int cmd_clear(const std::vector<std::string>& args);
        int cmd_cls(const std::vector<std::string>& args);
        int cmd_exit(const std::vector<std::string>& args);
        int cmd_quit(const std::vector<std::string>& args);
        int cmd_help(const std::vector<std::string>& args);
        int cmd_version(const std::vector<std::string>& args);
        int cmd_reload(const std::vector<std::string>& args);
        int cmd_install(const std::vector<std::string>& args);
        int cmd_plugins(const std::vector<std::string>& args);
        int cmd_which(const std::vector<std::string>& args);
        int cmd_export(const std::vector<std::string>& args);
        int cmd_time(const std::vector<std::string>& args);
        int cmd_date(const std::vector<std::string>& args);
        
        void initialize_builtin_commands();
        void load_config();
        void save_config();
        std::string expand_variables(const std::string& input);
        int execute_external_command(const std::vector<std::string>& args);
        
    public:
        Shell();
        ~Shell();
        
        // Main shell operations
        void run();
        int execute_command(const std::string& command_line);
        
        // Getters/Setters
        const std::string& get_current_directory() const { return current_directory_; }
        void set_current_directory(const std::string& dir) { current_directory_ = dir; }
        
        const std::string& get_prompt() const { return prompt_; }
        void set_prompt(const std::string& prompt) { prompt_ = prompt; }
        
        const std::map<std::string, std::string>& get_variables() const { return variables_; }
        void set_variable(const std::string& name, const std::string& value) { variables_[name] = value; }
        std::string get_variable(const std::string& name) const;
        
        const std::map<std::string, std::string>& get_aliases() const { return aliases_; }
        void set_alias(const std::string& name, const std::string& command) { aliases_[name] = command; }
        
        void add_to_history(const std::string& command) { history_.push_back(command); }
        const std::vector<std::string>& get_history() const { return history_; }
    };
    
    class CommandParser {
    public:
        struct ParsedCommand {
            std::vector<std::string> args;
            std::string input_redirect;
            std::string output_redirect;
            bool append_output = false;
            bool background = false;
        };
        
        static ParsedCommand parse(const std::string& command_line);
        static std::vector<std::string> tokenize(const std::string& input);
        static std::string trim(const std::string& str);
    };
    
    class PluginManager {
    private:
        std::map<std::string, HMODULE> loaded_plugins_;
        std::map<std::string, PluginCommandFunction> plugin_commands_;
        Shell* shell_;
        
    public:
        PluginManager(Shell* shell);
        ~PluginManager();
        
        bool load_plugin(const std::string& plugin_path);
        void unload_plugin(const std::string& plugin_name);
        void reload_plugins();
        bool execute_plugin_command(const std::string& command, const std::vector<std::string>& args);
        std::vector<std::string> get_plugin_commands() const;
        void scan_and_load_plugins();
    };

    // Utility functions
    namespace Utils {
        std::string get_current_time();
        std::string get_current_date();
        std::string get_executable_directory();
        std::string get_config_directory();
        bool file_exists(const std::string& filename);
        bool create_directory_if_not_exists(const std::string& path);
        std::vector<std::string> list_files_in_directory(const std::string& path, const std::string& extension = "");
        void set_console_color(int color);
        void reset_console_color();
    }
    
    // Constants
    namespace Constants {
        constexpr const char* VERSION = "1.0.0";
        constexpr const char* DEFAULT_PROMPT = "VaultShell> ";
        constexpr const char* CONFIG_FILE = "vaultshell.conf";
        constexpr const char* PLUGIN_EXTENSION = ".vsh";
        
        // Console colors
        constexpr int COLOR_DEFAULT = 7;
        constexpr int COLOR_ERROR = 12;
        constexpr int COLOR_SUCCESS = 10;
        constexpr int COLOR_INFO = 11;
        constexpr int COLOR_WARNING = 14;
    }
}