#ifndef SHELL_H
#define SHELL_H

#include <string>
#include <vector>
#include <map>
#include <functional>

class VaultShell {
private:
    std::map<std::string, std::string> environment;
    std::vector<std::string> history;
    std::string currentDirectory;
    bool running;
    
    // Command handlers
    std::map<std::string, std::function<void(const std::vector<std::string>&)>> commands;
    
    void setupCommands();
    void executeCommand(const std::string& input);
    std::string getPrompt() const;
    
    // Built-in commands
    void cmdHelp(const std::vector<std::string>& args);
    void cmdExit(const std::vector<std::string>& args);
    void cmdCd(const std::vector<std::string>& args);
    void cmdLs(const std::vector<std::string>& args);
    void cmdPwd(const std::vector<std::string>& args);
    void cmdHistory(const std::vector<std::string>& args);
    void cmdClear(const std::vector<std::string>& args);
    void cmdEcho(const std::vector<std::string>& args);
    void cmdSet(const std::vector<std::string>& args);
    void cmdGet(const std::vector<std::string>& args);

public:
    VaultShell();
    ~VaultShell();
    
    void initialize();
    void run();
    void stop();
};

#endif // SHELL_H