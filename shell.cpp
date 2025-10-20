#include "shell.h"
#include "command_parser.h"
#include <iostream>
#include <filesystem>
#include <algorithm>

VaultShell::VaultShell() : running(false) {
    currentDirectory = std::filesystem::current_path().string();
}

VaultShell::~VaultShell() {
    // Cleanup if needed
}

void VaultShell::initialize() {
    setupCommands();
    running = true;
    
    // Set default environment variables
    environment["PS1"] = "[VaultShell]$ ";
    environment["HOME"] = std::filesystem::current_path().string();
    environment["PATH"] = "/usr/local/bin:/usr/bin:/bin";
}

void VaultShell::setupCommands() {
    commands["help"] = [this](const std::vector<std::string>& args) { cmdHelp(args); };
    commands["exit"] = [this](const std::vector<std::string>& args) { cmdExit(args); };
    commands["cd"] = [this](const std::vector<std::string>& args) { cmdCd(args); };
    commands["ls"] = [this](const std::vector<std::string>& args) { cmdLs(args); };
    commands["pwd"] = [this](const std::vector<std::string>& args) { cmdPwd(args); };
    commands["history"] = [this](const std::vector<std::string>& args) { cmdHistory(args); };
    commands["clear"] = [this](const std::vector<std::string>& args) { cmdClear(args); };
    commands["echo"] = [this](const std::vector<std::string>& args) { cmdEcho(args); };
    commands["set"] = [this](const std::vector<std::string>& args) { cmdSet(args); };
    commands["get"] = [this](const std::vector<std::string>& args) { cmdGet(args); };
}

void VaultShell::run() {
    std::string input;
    
    while (running) {
        std::cout << getPrompt();
        std::getline(std::cin, input);
        
        if (!input.empty()) {
            history.push_back(input);
            executeCommand(input);
        }
    }
}

void VaultShell::executeCommand(const std::string& input) {
    CommandParser parser;
    auto tokens = parser.parse(input);
    
    if (tokens.empty()) return;
    
    std::string command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    
    auto it = commands.find(command);
    if (it != commands.end()) {
        it->second(args);
    } else {
        std::cout << "Command not found: " << command << std::endl;
        std::cout << "Type 'help' for available commands." << std::endl;
    }
}

std::string VaultShell::getPrompt() const {
    return environment.at("PS1");
}

void VaultShell::stop() {
    running = false;
}

// Command implementations
void VaultShell::cmdHelp(const std::vector<std::string>& args) {
    std::cout << "VaultShell - Available Commands:\n";
    std::cout << "  help     - Show this help message\n";
    std::cout << "  exit     - Exit the shell\n";
    std::cout << "  cd       - Change directory\n";
    std::cout << "  ls       - List directory contents\n";
    std::cout << "  pwd      - Print working directory\n";
    std::cout << "  history  - Show command history\n";
    std::cout << "  clear    - Clear the screen\n";
    std::cout << "  echo     - Print text to output\n";
    std::cout << "  set      - Set environment variable\n";
    std::cout << "  get      - Get environment variable\n";
}

void VaultShell::cmdExit(const std::vector<std::string>& args) {
    std::cout << "Goodbye!\n";
    stop();
}

void VaultShell::cmdCd(const std::vector<std::string>& args) {
    std::string path = args.empty() ? environment["HOME"] : args[0];
    
    try {
        std::filesystem::current_path(path);
        currentDirectory = std::filesystem::current_path().string();
    } catch (const std::exception& e) {
        std::cout << "cd: " << e.what() << std::endl;
    }
}

void VaultShell::cmdLs(const std::vector<std::string>& args) {
    try {
        for (const auto& entry : std::filesystem::directory_iterator(".")) {
            std::cout << entry.path().filename().string() << "  ";
        }
        std::cout << std::endl;
    } catch (const std::exception& e) {
        std::cout << "ls: " << e.what() << std::endl;
    }
}

void VaultShell::cmdPwd(const std::vector<std::string>& args) {
    std::cout << std::filesystem::current_path().string() << std::endl;
}

void VaultShell::cmdHistory(const std::vector<std::string>& args) {
    for (size_t i = 0; i < history.size(); ++i) {
        std::cout << i + 1 << "  " << history[i] << std::endl;
    }
}

void VaultShell::cmdClear(const std::vector<std::string>& args) {
    system("clear || cls");
}

void VaultShell::cmdEcho(const std::vector<std::string>& args) {
    for (size_t i = 0; i < args.size(); ++i) {
        if (i > 0) std::cout << " ";
        std::cout << args[i];
    }
    std::cout << std::endl;
}

void VaultShell::cmdSet(const std::vector<std::string>& args) {
    if (args.size() < 2) {
        std::cout << "Usage: set <variable> <value>" << std::endl;
        return;
    }
    environment[args[0]] = args[1];
    std::cout << "Set " << args[0] << " = " << args[1] << std::endl;
}

void VaultShell::cmdGet(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cout << "Usage: get <variable>" << std::endl;
        return;
    }
    
    auto it = environment.find(args[0]);
    if (it != environment.end()) {
        std::cout << it->second << std::endl;
    } else {
        std::cout << "Variable not found: " << args[0] << std::endl;
    }
}