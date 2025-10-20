#include "../include/VaultShell.h"
#include <iostream>
#include <exception>

int main(int argc, char* argv[]) {
    try {
        VaultShell::Shell shell;
        
        // Check for command line arguments
        if (argc > 1) {
            // Execute command from command line
            std::string command_line;
            for (int i = 1; i < argc; ++i) {
                if (i > 1) command_line += " ";
                command_line += argv[i];
            }
            return shell.execute_command(command_line);
        } else {
            // Interactive mode
            shell.run();
        }
        
        return 0;
    } catch (const std::exception& e) {
        VaultShell::Utils::set_console_color(VaultShell::Constants::COLOR_ERROR);
        std::cerr << "Fatal error: " << e.what() << std::endl;
        VaultShell::Utils::reset_console_color();
        return 1;
    } catch (...) {
        VaultShell::Utils::set_console_color(VaultShell::Constants::COLOR_ERROR);
        std::cerr << "Unknown fatal error occurred!" << std::endl;
        VaultShell::Utils::reset_console_color();
        return 1;
    }
}