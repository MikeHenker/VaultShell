/*
 * VaultShell - The Ultimate Extensible Terminal
 * Single-file implementation for easy compilation and deployment
 * Author: VaultShell Team
 * Version: 2.0.0 Simplified Edition
 */

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>
#include <winsock2.h>
#include <windows.h>
#include <wininet.h>
#include <urlmon.h>
#include <shlobj.h>
#include <psapi.h>
#include <tlhelp32.h>
#include <iphlpapi.h>
#include <ctime>
#include <regex>
#include <thread>
#include <chrono>

#pragma comment(lib, "wininet.lib")
#pragma comment(lib, "urlmon.lib")
#pragma comment(lib, "psapi.lib")
#pragma comment(lib, "iphlpapi.lib")
#pragma comment(lib, "ws2_32.lib")

class VaultShell {
private:
    std::string version_ = "2.0.0";
    std::string prompt_ = "VaultShell> ";
    std::string current_dir_;
    std::map<std::string, std::string> variables_;
    std::map<std::string, std::string> aliases_;
    std::vector<std::string> history_;
    bool running_ = true;

public:
    VaultShell() {
        char buffer[MAX_PATH];
        GetCurrentDirectoryA(MAX_PATH, buffer);
        current_dir_ = std::string(buffer);
        load_config();
        setup_console();
        show_banner();
    }

    void setup_console() {
        SetConsoleTitleA("VaultShell - The Ultimate Terminal");
        
        // Enable ANSI colors
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }

    void show_banner() {
        std::cout << "\033[36m" << R"(
 ██╗   ██╗ █████╗ ██╗   ██╗██╗  ████████╗███████╗██╗  ██╗███████╗██╗     ██╗     
 ██║   ██║██╔══██╗██║   ██║██║  ╚══██╔══╝██╔════╝██║  ██║██╔════╝██║     ██║     
 ██║   ██║███████║██║   ██║██║     ██║   ███████╗███████║█████╗  ██║     ██║     
 ╚██╗ ██╔╝██╔══██║██║   ██║██║     ██║   ╚════██║██╔══██║██╔══╝  ██║     ██║     
  ╚████╔╝ ██║  ██║╚██████╔╝███████╗██║   ███████║██║  ██║███████╗███████╗███████╗
   ╚═══╝  ╚═╝  ╚═╝ ╚═════╝ ╚══════╝╚═╝   ╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝╚══════╝
)" << "\033[0m" << std::endl;
        
        std::cout << "\033[32mVaultShell " << version_ << " - The Terminal That Can Do Everything!\033[0m" << std::endl;
        std::cout << "Type 'help' for commands or 'tutorial' to get started" << std::endl << std::endl;
    }

    void run() {
        std::string input;
        while (running_) {
            std::cout << "\033[33m" << prompt_ << "\033[0m";
            if (!std::getline(std::cin, input)) break;
            
            input = trim(input);
            if (input.empty()) continue;
            
            history_.push_back(input);
            execute_command(input);
        }
    }

    void execute_command(const std::string& cmd) {
        auto parts = tokenize(cmd);
        if (parts.empty()) return;
        
        std::string command = parts[0];
        std::transform(command.begin(), command.end(), command.begin(), ::tolower);
        
        // Check aliases first
        if (aliases_.count(command)) {
            execute_command(aliases_[command] + " " + join_args(parts, 1));
            return;
        }
        
        try {
            // Basic Commands
            if (command == "help") cmd_help(parts);
            else if (command == "tutorial") cmd_tutorial(parts);
            else if (command == "exit" || command == "quit") cmd_exit(parts);
            else if (command == "clear" || command == "cls") cmd_clear(parts);
            else if (command == "version") cmd_version(parts);
            
            // Navigation & File Operations
            else if (command == "cd") cmd_cd(parts);
            else if (command == "ls" || command == "dir") cmd_ls(parts);
            else if (command == "pwd") cmd_pwd(parts);
            else if (command == "mkdir") cmd_mkdir(parts);
            else if (command == "rmdir") cmd_rmdir(parts);
            else if (command == "touch") cmd_touch(parts);
            else if (command == "copy" || command == "cp") cmd_copy(parts);
            else if (command == "move" || command == "mv") cmd_move(parts);
            else if (command == "del" || command == "rm") cmd_delete(parts);
            else if (command == "find") cmd_find(parts);
            else if (command == "tree") cmd_tree(parts);
            
            // Text Operations
            else if (command == "echo") cmd_echo(parts);
            else if (command == "cat" || command == "type") cmd_cat(parts);
            else if (command == "grep") cmd_grep(parts);
            else if (command == "edit") cmd_edit(parts);
            else if (command == "head") cmd_head(parts);
            else if (command == "tail") cmd_tail(parts);
            
            // System Information
            else if (command == "sysinfo") cmd_sysinfo(parts);
            else if (command == "processes" || command == "ps") cmd_processes(parts);
            else if (command == "services") cmd_services(parts);
            else if (command == "drives") cmd_drives(parts);
            else if (command == "memory") cmd_memory(parts);
            else if (command == "cpu") cmd_cpu(parts);
            else if (command == "uptime") cmd_uptime(parts);
            
            // Network Operations
            else if (command == "ping") cmd_ping(parts);
            else if (command == "wget" || command == "download") cmd_wget(parts);
            else if (command == "netstat") cmd_netstat(parts);
            else if (command == "ipconfig") cmd_ipconfig(parts);
            else if (command == "scan") cmd_scan(parts);
            
            // Variables & Environment
            else if (command == "set") cmd_set(parts);
            else if (command == "get") cmd_get(parts);
            else if (command == "env") cmd_env(parts);
            else if (command == "alias") cmd_alias(parts);
            else if (command == "unalias") cmd_unalias(parts);
            
            // Utilities
            else if (command == "history") cmd_history(parts);
            else if (command == "calc") cmd_calc(parts);
            else if (command == "time") cmd_time(parts);
            else if (command == "date") cmd_date(parts);
            else if (command == "calendar") cmd_calendar(parts);
            else if (command == "weather") cmd_weather(parts);
            
            // Development Tools
            else if (command == "compile") cmd_compile(parts);
            else if (command == "run") cmd_run(parts);
            else if (command == "git") cmd_git(parts);
            else if (command == "json") cmd_json(parts);
            else if (command == "base64") cmd_base64(parts);
            else if (command == "hash") cmd_hash(parts);
            
            // Package Management
            else if (command == "install") cmd_install(parts);
            else if (command == "plugins") cmd_plugins(parts);
            else if (command == "update") cmd_update(parts);
            
            // Admin Operations
            else if (command == "admin") cmd_admin(parts);
            else if (command == "users") cmd_users(parts);
            else if (command == "registry") cmd_registry(parts);
            
            // Multimedia
            else if (command == "play") cmd_play(parts);
            else if (command == "screenshot") cmd_screenshot(parts);
            
            // Try external command
            else {
                cmd_external(parts);
            }
        } catch (const std::exception& e) {
            std::cout << "\033[31mError: " << e.what() << "\033[0m" << std::endl;
        }
    }

    // === COMMAND IMPLEMENTATIONS ===

    void cmd_help(const std::vector<std::string>& args) {
        std::cout << "\033[32m=== VaultShell Commands ===\033[0m" << std::endl;
        
        std::vector<std::pair<std::string, std::string>> commands = {
            {"Basic", ""},
            {"help", "Show this help message"},
            {"tutorial", "Interactive tutorial for new users"},
            {"exit, quit", "Exit VaultShell"},
            {"clear, cls", "Clear the screen"},
            {"version", "Show VaultShell version"},
            
            {"Navigation & Files", ""},
            {"cd [path]", "Change directory"},
            {"ls, dir [path]", "List directory contents"},
            {"pwd", "Show current directory"},
            {"mkdir <name>", "Create directory"},
            {"rmdir <name>", "Remove directory"},
            {"touch <file>", "Create empty file"},
            {"copy <src> <dst>", "Copy file/directory"},
            {"move <src> <dst>", "Move file/directory"},
            {"del, rm <file>", "Delete file"},
            {"find <pattern>", "Find files matching pattern"},
            {"tree [path]", "Show directory tree"},
            
            {"Text Operations", ""},
            {"echo <text>", "Print text"},
            {"cat, type <file>", "Display file contents"},
            {"grep <pattern> <file>", "Search text in file"},
            {"edit <file>", "Edit file in notepad"},
            {"head <file> [n]", "Show first n lines"},
            {"tail <file> [n]", "Show last n lines"},
            
            {"System Info", ""},
            {"sysinfo", "Complete system information"},
            {"processes, ps", "List running processes"},
            {"services", "List Windows services"},
            {"drives", "Show disk drives"},
            {"memory", "Memory usage information"},
            {"cpu", "CPU information"},
            {"uptime", "System uptime"},
            
            {"Network", ""},
            {"ping <host>", "Ping a host"},
            {"wget <url>", "Download file from URL"},
            {"netstat", "Show network connections"},
            {"ipconfig", "Show IP configuration"},
            {"scan <ip>", "Scan ports on IP address"},
            
            {"Variables", ""},
            {"set <var> <value>", "Set variable"},
            {"get <var>", "Get variable value"},
            {"env", "Show environment variables"},
            {"alias <name> <cmd>", "Create command alias"},
            
            {"Utilities", ""},
            {"calc <expression>", "Calculate expression"},
            {"time", "Show current time"},
            {"date", "Show current date"},
            {"calendar", "Show calendar"},
            {"weather [city]", "Get weather information"},
            
            {"Development", ""},
            {"compile <file>", "Compile C++ file"},
            {"run <file>", "Run executable"},
            {"git <command>", "Git operations"},
            {"json <file>", "Format JSON file"},
            {"base64 <text>", "Base64 encode/decode"},
            {"hash <text>", "Generate hash"},
            
            {"Admin", ""},
            {"admin", "Run command as administrator"},
            {"users", "List system users"},
            {"registry <key>", "Query registry"},
            
            {"Multimedia", ""},
            {"play <file>", "Play audio/video file"},
            {"screenshot", "Take screenshot"},
        };
        
        std::string current_category;
        for (const auto& cmd : commands) {
            if (cmd.second.empty()) {
                current_category = cmd.first;
                std::cout << "\n\033[36m" << current_category << ":\033[0m" << std::endl;
            } else {
                std::cout << "  \033[33m" << cmd.first << "\033[0m - " << cmd.second << std::endl;
            }
        }
        
        std::cout << "\nUse 'tutorial' for a guided walkthrough!" << std::endl;
    }

    void cmd_tutorial(const std::vector<std::string>& args) {
        std::cout << "\033[32m=== VaultShell Tutorial ===\033[0m" << std::endl;
        std::cout << "Welcome to VaultShell! Let's learn the basics:" << std::endl << std::endl;
        
        std::cout << "1. Navigation:" << std::endl;
        std::cout << "   Try: ls (list files), cd Documents (change directory), pwd (current location)" << std::endl << std::endl;
        
        std::cout << "2. File Operations:" << std::endl;
        std::cout << "   Try: touch test.txt (create file), cat test.txt (view file), del test.txt (delete)" << std::endl << std::endl;
        
        std::cout << "3. System Information:" << std::endl;
        std::cout << "   Try: sysinfo (full system info), processes (running programs), memory (RAM usage)" << std::endl << std::endl;
        
        std::cout << "4. Variables and Aliases:" << std::endl;
        std::cout << "   Try: set name YourName, get name, alias ll \"ls\"" << std::endl << std::endl;
        
        std::cout << "5. Advanced Features:" << std::endl;
        std::cout << "   Try: calc 2+2*3, weather London, compile hello.cpp" << std::endl << std::endl;
        
        std::cout << "Type 'help' anytime to see all available commands!" << std::endl;
    }

    void cmd_exit(const std::vector<std::string>& args) {
        save_config();
        std::cout << "Goodbye! Thanks for using VaultShell!" << std::endl;
        running_ = false;
    }

    void cmd_clear(const std::vector<std::string>& args) {
        system("cls");
        show_banner();
    }

    void cmd_version(const std::vector<std::string>& args) {
        std::cout << "VaultShell " << version_ << " - Simplified Edition" << std::endl;
        std::cout << "Built for Windows with love ❤️" << std::endl;
    }

    void cmd_cd(const std::vector<std::string>& args) {
        std::string path = args.size() > 1 ? args[1] : get_home_dir();
        if (SetCurrentDirectoryA(path.c_str())) {
            char buffer[MAX_PATH];
            GetCurrentDirectoryA(MAX_PATH, buffer);
            current_dir_ = std::string(buffer);
        } else {
            std::cout << "Cannot change to directory: " << path << std::endl;
        }
    }

    void cmd_ls(const std::vector<std::string>& args) {
        std::string path = args.size() > 1 ? args[1] : ".";
        try {
            for (const auto& entry : std::filesystem::directory_iterator(path)) {
                if (entry.is_directory()) {
                    std::cout << "\033[34m📁 " << entry.path().filename().string() << "/\033[0m" << std::endl;
                } else {
                    std::string ext = entry.path().extension().string();
                    std::string icon = get_file_icon(ext);
                    std::cout << icon << " " << entry.path().filename().string() << std::endl;
                }
            }
        } catch (const std::exception& e) {
            std::cout << "Error listing directory: " << e.what() << std::endl;
        }
    }

    void cmd_pwd(const std::vector<std::string>& args) {
        std::cout << current_dir_ << std::endl;
    }

    void cmd_echo(const std::vector<std::string>& args) {
        std::string text = join_args(args, 1);
        text = expand_variables(text);
        std::cout << text << std::endl;
    }

    void cmd_sysinfo(const std::vector<std::string>& args) {
        std::cout << "\033[36m" << std::string(50, '=') << std::endl;
        std::cout << "COMPLETE SYSTEM INFORMATION" << std::endl;
        std::cout << std::string(50, '=') << "\033[0m" << std::endl;
        
        // Computer info
        char computer_name[MAX_COMPUTERNAME_LENGTH + 1];
        DWORD name_size = sizeof(computer_name);
        if (GetComputerNameA(computer_name, &name_size)) {
            std::cout << "🖥️  Computer: " << computer_name << std::endl;
        }
        
        // User info
        char username[256];
        DWORD username_size = sizeof(username);
        if (GetUserNameA(username, &username_size)) {
            std::cout << "👤 User: " << username << std::endl;
        }
        
        // OS Version
        std::cout << "🪟 OS: Windows " << get_windows_version() << std::endl;
        
        // Memory
        MEMORYSTATUSEX mem;
        mem.dwLength = sizeof(mem);
        if (GlobalMemoryStatusEx(&mem)) {
            std::cout << "💾 RAM: " << (mem.ullTotalPhys / (1024*1024*1024)) << " GB total, " 
                      << (mem.ullAvailPhys / (1024*1024*1024)) << " GB available" << std::endl;
        }
        
        // CPU
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        std::cout << "⚡ CPU: " << si.dwNumberOfProcessors << " cores" << std::endl;
        
        // Current time
        auto now = std::time(nullptr);
        auto tm = *std::localtime(&now);
        std::cout << "🕒 Time: " << std::put_time(&tm, "%Y-%m-%d %H:%M:%S") << std::endl;
    }

    void cmd_calc(const std::vector<std::string>& args) {
        if (args.size() < 2) {
            std::cout << "Usage: calc <expression>" << std::endl;
            std::cout << "Example: calc 2+2*3" << std::endl;
            return;
        }
        
        std::string expr = join_args(args, 1);
        try {
            double result = evaluate_expression(expr);
            std::cout << "🧮 " << expr << " = " << result << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Calculation error: " << e.what() << std::endl;
        }
    }

    void cmd_ping(const std::vector<std::string>& args) {
        if (args.size() < 2) {
            std::cout << "Usage: ping <hostname>" << std::endl;
            return;
        }
        
        std::string command = "ping -n 4 " + args[1];
        system(command.c_str());
    }

    void cmd_wget(const std::vector<std::string>& args) {
        if (args.size() < 2) {
            std::cout << "Usage: wget <url> [filename]" << std::endl;
            return;
        }
        
        std::string url = args[1];
        std::string filename = args.size() > 2 ? args[2] : get_filename_from_url(url);
        
        std::cout << "Downloading " << url << " to " << filename << "..." << std::endl;
        
        if (download_file(url, filename)) {
            std::cout << "✅ Download completed: " << filename << std::endl;
        } else {
            std::cout << "❌ Download failed!" << std::endl;
        }
    }

    void cmd_processes(const std::vector<std::string>& args) {
        std::cout << "\033[36mRunning Processes:\033[0m" << std::endl;
        std::cout << "PID\tNAME\t\t\tMEMORY" << std::endl;
        std::cout << "---\t----\t\t\t------" << std::endl;
        
        HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
        if (hSnapshot == INVALID_HANDLE_VALUE) return;
        
        PROCESSENTRY32 pe;
        pe.dwSize = sizeof(pe);
        
        if (Process32First(hSnapshot, &pe)) {
            do {
                HANDLE hProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, pe.th32ProcessID);
                if (hProcess) {
                    PROCESS_MEMORY_COUNTERS pmc;
                    if (GetProcessMemoryInfo(hProcess, &pmc, sizeof(pmc))) {
                        std::cout << pe.th32ProcessID << "\t" 
                                  << std::string(pe.szExeFile).substr(0, 20) << "\t\t"
                                  << (pmc.WorkingSetSize / 1024 / 1024) << " MB" << std::endl;
                    }
                    CloseHandle(hProcess);
                }
            } while (Process32Next(hSnapshot, &pe));
        }
        
        CloseHandle(hSnapshot);
    }

    void cmd_compile(const std::vector<std::string>& args) {
        if (args.size() < 2) {
            std::cout << "Usage: compile <source_file.cpp>" << std::endl;
            return;
        }
        
        std::string source = args[1];
        std::string output = source.substr(0, source.find_last_of('.')) + ".exe";
        
        // Try different compilers
        std::vector<std::string> compilers = {
            "g++ -o " + output + " " + source,
            "cl /Fe:" + output + " " + source,
            "clang++ -o " + output + " " + source
        };
        
        std::cout << "Compiling " << source << "..." << std::endl;
        
        for (const auto& cmd : compilers) {
            if (system(cmd.c_str()) == 0) {
                std::cout << "✅ Compilation successful: " << output << std::endl;
                return;
            }
        }
        
        std::cout << "❌ Compilation failed! Make sure you have a C++ compiler installed." << std::endl;
    }

    void cmd_install(const std::vector<std::string>& args) {
        if (args.empty() || args.size() < 2) {
            std::cout << "VaultShell Package Manager" << std::endl;
            std::cout << "Available packages:" << std::endl;
            std::cout << "  - git        : Git version control" << std::endl;
            std::cout << "  - python     : Python interpreter" << std::endl;
            std::cout << "  - node       : Node.js runtime" << std::endl;
            std::cout << "  - vscode     : Visual Studio Code" << std::endl;
            std::cout << "  - chrome     : Google Chrome" << std::endl;
            std::cout << "Usage: install <package>" << std::endl;
            return;
        }
        
        std::string package = args[1];
        std::cout << "Installing " << package << "..." << std::endl;
        
        // Package installation logic would go here
        // For now, just show what would be installed
        std::map<std::string, std::string> packages = {
            {"git", "winget install Git.Git"},
            {"python", "winget install Python.Python.3"},
            {"node", "winget install OpenJS.NodeJS"},
            {"vscode", "winget install Microsoft.VisualStudioCode"},
            {"chrome", "winget install Google.Chrome"}
        };
        
        if (packages.count(package)) {
            std::cout << "Running: " << packages[package] << std::endl;
            system(packages[package].c_str());
        } else {
            std::cout << "Package not found: " << package << std::endl;
        }
    }

    void cmd_external(const std::vector<std::string>& args) {
        std::string command = join_args(args, 0);
        int result = system(command.c_str());
        if (result != 0) {
            std::cout << "Command not found or failed: " << command << std::endl;
        }
    }

    // Add more command implementations...
    void cmd_mkdir(const std::vector<std::string>& args) {
        if (args.size() < 2) { std::cout << "Usage: mkdir <directory>" << std::endl; return; }
        std::filesystem::create_directories(args[1]);
    }

    void cmd_set(const std::vector<std::string>& args) {
        if (args.size() < 3) { std::cout << "Usage: set <var> <value>" << std::endl; return; }
        variables_[args[1]] = join_args(args, 2);
    }

    void cmd_get(const std::vector<std::string>& args) {
        if (args.size() < 2) { std::cout << "Usage: get <var>" << std::endl; return; }
        std::cout << get_variable(args[1]) << std::endl;
    }

    void cmd_alias(const std::vector<std::string>& args) {
        if (args.size() < 3) {
            for (const auto& alias : aliases_) {
                std::cout << alias.first << " = " << alias.second << std::endl;
            }
            return;
        }
        aliases_[args[1]] = join_args(args, 2);
    }

    void cmd_history(const std::vector<std::string>& args) {
        for (size_t i = 0; i < history_.size(); ++i) {
            std::cout << i + 1 << ": " << history_[i] << std::endl;
        }
    }

    void cmd_time(const std::vector<std::string>& args) {
        auto now = std::time(nullptr);
        auto tm = *std::localtime(&now);
        std::cout << "🕒 Current time: " << std::put_time(&tm, "%H:%M:%S") << std::endl;
    }

    void cmd_date(const std::vector<std::string>& args) {
        auto now = std::time(nullptr);
        auto tm = *std::localtime(&now);
        std::cout << "📅 Current date: " << std::put_time(&tm, "%Y-%m-%d") << std::endl;
    }

    // Stub implementations for other commands (add full implementations as needed)
    void cmd_rmdir(const std::vector<std::string>& args) { if (args.size() > 1) std::filesystem::remove_all(args[1]); }
    void cmd_touch(const std::vector<std::string>& args) { if (args.size() > 1) std::ofstream(args[1]); }
    void cmd_copy(const std::vector<std::string>& args) { if (args.size() > 2) std::filesystem::copy(args[1], args[2]); }
    void cmd_move(const std::vector<std::string>& args) { if (args.size() > 2) std::filesystem::rename(args[1], args[2]); }
    void cmd_delete(const std::vector<std::string>& args) { if (args.size() > 1) std::filesystem::remove(args[1]); }
    void cmd_find(const std::vector<std::string>& args) { std::cout << "Find command - implementation needed" << std::endl; }
    void cmd_tree(const std::vector<std::string>& args) { system("tree"); }
    void cmd_cat(const std::vector<std::string>& args) { if (args.size() > 1) { std::ifstream f(args[1]); std::cout << f.rdbuf(); } }
    void cmd_grep(const std::vector<std::string>& args) { std::cout << "Grep command - implementation needed" << std::endl; }
    void cmd_edit(const std::vector<std::string>& args) { if (args.size() > 1) system(("notepad " + args[1]).c_str()); }
    void cmd_head(const std::vector<std::string>& args) { std::cout << "Head command - implementation needed" << std::endl; }
    void cmd_tail(const std::vector<std::string>& args) { std::cout << "Tail command - implementation needed" << std::endl; }
    void cmd_services(const std::vector<std::string>& args) { system("sc query state= all"); }
    void cmd_drives(const std::vector<std::string>& args) { system("wmic logicaldisk get size,freespace,caption"); }
    void cmd_memory(const std::vector<std::string>& args) { system("wmic OS get TotalVisibleMemorySize,FreePhysicalMemory"); }
    void cmd_cpu(const std::vector<std::string>& args) { system("wmic cpu get name,numberofcores,maxclockspeed"); }
    void cmd_uptime(const std::vector<std::string>& args) { system("systeminfo | findstr \"System Boot Time\""); }
    void cmd_netstat(const std::vector<std::string>& args) { system("netstat -an"); }
    void cmd_ipconfig(const std::vector<std::string>& args) { system("ipconfig /all"); }
    void cmd_scan(const std::vector<std::string>& args) { std::cout << "Port scan - implementation needed" << std::endl; }
    void cmd_env(const std::vector<std::string>& args) { system("set"); }
    void cmd_unalias(const std::vector<std::string>& args) { if (args.size() > 1) aliases_.erase(args[1]); }
    void cmd_calendar(const std::vector<std::string>& args) { std::cout << "Calendar - implementation needed" << std::endl; }
    void cmd_weather(const std::vector<std::string>& args) { std::cout << "Weather service - implementation needed" << std::endl; }
    void cmd_run(const std::vector<std::string>& args) { if (args.size() > 1) system(args[1].c_str()); }
    void cmd_git(const std::vector<std::string>& args) { system(join_args(args, 0).c_str()); }
    void cmd_json(const std::vector<std::string>& args) { std::cout << "JSON formatter - implementation needed" << std::endl; }
    void cmd_base64(const std::vector<std::string>& args) { std::cout << "Base64 encoder - implementation needed" << std::endl; }
    void cmd_hash(const std::vector<std::string>& args) { std::cout << "Hash generator - implementation needed" << std::endl; }
    void cmd_plugins(const std::vector<std::string>& args) { std::cout << "No plugins loaded in simplified version" << std::endl; }
    void cmd_update(const std::vector<std::string>& args) { std::cout << "Update feature - implementation needed" << std::endl; }
    void cmd_admin(const std::vector<std::string>& args) { std::cout << "Admin mode - implementation needed" << std::endl; }
    void cmd_users(const std::vector<std::string>& args) { system("net user"); }
    void cmd_registry(const std::vector<std::string>& args) { std::cout << "Registry query - implementation needed" << std::endl; }
    void cmd_play(const std::vector<std::string>& args) { std::cout << "Media player - implementation needed" << std::endl; }
    void cmd_screenshot(const std::vector<std::string>& args) { std::cout << "Screenshot tool - implementation needed" << std::endl; }

    // === UTILITY FUNCTIONS ===

    std::vector<std::string> tokenize(const std::string& str) {
        std::vector<std::string> tokens;
        std::istringstream iss(str);
        std::string token;
        
        bool in_quotes = false;
        std::string current_token;
        
        for (char c : str) {
            if (c == '"') {
                in_quotes = !in_quotes;
            } else if (c == ' ' && !in_quotes) {
                if (!current_token.empty()) {
                    tokens.push_back(current_token);
                    current_token.clear();
                }
            } else {
                current_token += c;
            }
        }
        
        if (!current_token.empty()) {
            tokens.push_back(current_token);
        }
        
        return tokens;
    }

    std::string trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t\r\n");
        if (start == std::string::npos) return "";
        size_t end = str.find_last_not_of(" \t\r\n");
        return str.substr(start, end - start + 1);
    }

    std::string join_args(const std::vector<std::string>& args, size_t start) {
        if (start >= args.size()) return "";
        
        std::string result;
        for (size_t i = start; i < args.size(); ++i) {
            if (i > start) result += " ";
            result += args[i];
        }
        return result;
    }

    std::string expand_variables(const std::string& text) {
        std::string result = text;
        std::regex var_regex(R"(\$\{([^}]+)\}|\$([A-Za-z_][A-Za-z0-9_]*))");
        
        std::smatch match;
        while (std::regex_search(result, match, var_regex)) {
            std::string var_name = match[1].matched ? match[1].str() : match[2].str();
            std::string var_value = get_variable(var_name);
            result.replace(match.position(), match.length(), var_value);
        }
        
        return result;
    }

    std::string get_variable(const std::string& name) const {
        auto it = variables_.find(name);
        if (it != variables_.end()) return it->second;
        
        char* env_var = getenv(name.c_str());
        return env_var ? std::string(env_var) : "";
    }

    std::string get_home_dir() {
        char path[MAX_PATH];
        if (SHGetFolderPathA(nullptr, CSIDL_PROFILE, nullptr, 0, path) == S_OK) {
            return std::string(path);
        }
        return "C:\\";
    }

    std::string get_file_icon(const std::string& ext) {
        if (ext == ".txt" || ext == ".md") return "📄";
        if (ext == ".exe" || ext == ".com") return "⚙️";
        if (ext == ".jpg" || ext == ".png" || ext == ".gif") return "🖼️";
        if (ext == ".mp3" || ext == ".wav") return "🎵";
        if (ext == ".mp4" || ext == ".avi") return "🎬";
        if (ext == ".zip" || ext == ".rar") return "📦";
        if (ext == ".cpp" || ext == ".c" || ext == ".h") return "💻";
        return "📄";
    }

    std::string get_windows_version() {
        return "10/11"; // Simplified
    }

    double evaluate_expression(const std::string& expr) {
        // Simple calculator - add full expression parser if needed
        if (expr.find('+') != std::string::npos) {
            size_t pos = expr.find('+');
            return std::stod(expr.substr(0, pos)) + std::stod(expr.substr(pos + 1));
        }
        if (expr.find('-') != std::string::npos) {
            size_t pos = expr.find('-');
            return std::stod(expr.substr(0, pos)) - std::stod(expr.substr(pos + 1));
        }
        if (expr.find('*') != std::string::npos) {
            size_t pos = expr.find('*');
            return std::stod(expr.substr(0, pos)) * std::stod(expr.substr(pos + 1));
        }
        if (expr.find('/') != std::string::npos) {
            size_t pos = expr.find('/');
            return std::stod(expr.substr(0, pos)) / std::stod(expr.substr(pos + 1));
        }
        return std::stod(expr);
    }

    std::string get_filename_from_url(const std::string& url) {
        size_t pos = url.find_last_of('/');
        return pos != std::string::npos ? url.substr(pos + 1) : "download";
    }

    bool download_file(const std::string& url, const std::string& filename) {
        // Simple download using Windows API
        return URLDownloadToFileA(nullptr, url.c_str(), filename.c_str(), 0, nullptr) == S_OK;
    }

    void load_config() {
        std::string config_path = get_home_dir() + "\\vaultshell.conf";
        std::ifstream config(config_path);
        
        if (!config.is_open()) return;
        
        std::string line;
        while (std::getline(config, line)) {
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;
            
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = trim(line.substr(0, pos));
                std::string value = trim(line.substr(pos + 1));
                
                if (key == "prompt") prompt_ = value;
                else if (key.substr(0, 5) == "alias") {
                    size_t space = key.find(' ');
                    if (space != std::string::npos) {
                        aliases_[key.substr(space + 1)] = value;
                    }
                } else if (key.substr(0, 3) == "var") {
                    size_t space = key.find(' ');
                    if (space != std::string::npos) {
                        variables_[key.substr(space + 1)] = value;
                    }
                }
            }
        }
    }

    void save_config() {
        std::string config_path = get_home_dir() + "\\vaultshell.conf";
        std::ofstream config(config_path);
        
        if (!config.is_open()) return;
        
        config << "# VaultShell Configuration" << std::endl;
        config << "prompt=" << prompt_ << std::endl;
        
        for (const auto& alias : aliases_) {
            config << "alias " << alias.first << "=" << alias.second << std::endl;
        }
        
        for (const auto& var : variables_) {
            config << "var " << var.first << "=" << var.second << std::endl;
        }
    }
};

// Main function
int main(int argc, char* argv[]) {
    try {
        VaultShell shell;
        
        if (argc > 1) {
            // Execute command from arguments
            std::string command;
            for (int i = 1; i < argc; ++i) {
                if (i > 1) command += " ";
                command += argv[i];
            }
            shell.execute_command(command);
        } else {
            // Interactive mode
            shell.run();
        }
        
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }
}

/*
 * Compilation Instructions:
 * 
 * Simple compile (Windows):
 * g++ -std=c++17 -o VaultShell.exe VaultShellSimple.cpp -lwininet -lurlmon -lpsapi -liphlpapi -lws2_32
 * 
 * Or with Visual Studio:
 * cl /std:c++17 /Fe:VaultShell.exe VaultShellSimple.cpp wininet.lib psapi.lib iphlpapi.lib ws2_32.lib
 */