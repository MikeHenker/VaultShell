#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <filesystem>
#include <fstream>
#include "shell.h"
#include "command_parser.h"

int main(int argc, char* argv[]) {
    VaultShell shell;
    
    std::cout << "VaultShell v1.0.0 - Secure Command Environment\n";
    std::cout << "Type 'help' for available commands or 'exit' to quit.\n\n";
    
    // Initialize shell environment
    shell.initialize();
    
    // Main shell loop
    shell.run();
    
    return 0;
}