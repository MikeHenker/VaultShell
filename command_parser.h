#ifndef COMMAND_PARSER_H
#define COMMAND_PARSER_H

#include <string>
#include <vector>

class CommandParser {
public:
    CommandParser();
    ~CommandParser();
    
    std::vector<std::string> parse(const std::string& input);
    
private:
    std::vector<std::string> tokenize(const std::string& input);
    std::string expandVariables(const std::string& token);
    void handleQuotes(std::vector<std::string>& tokens);
};

#endif // COMMAND_PARSER_H