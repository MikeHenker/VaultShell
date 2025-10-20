#include "command_parser.h"
#include <sstream>
#include <algorithm>

CommandParser::CommandParser() {
}

CommandParser::~CommandParser() {
}

std::vector<std::string> CommandParser::parse(const std::string& input) {
    if (input.empty()) {
        return {};
    }
    
    // Remove leading/trailing whitespace
    std::string trimmed = input;
    trimmed.erase(0, trimmed.find_first_not_of(" \t"));
    trimmed.erase(trimmed.find_last_not_of(" \t") + 1);
    
    // Tokenize the input
    auto tokens = tokenize(trimmed);
    
    // Handle quotes and variable expansion
    handleQuotes(tokens);
    
    return tokens;
}

std::vector<std::string> CommandParser::tokenize(const std::string& input) {
    std::vector<std::string> tokens;
    std::istringstream iss(input);
    std::string token;
    
    while (iss >> token) {
        tokens.push_back(token);
    }
    
    return tokens;
}

std::string CommandParser::expandVariables(const std::string& token) {
    // Simple variable expansion (could be enhanced)
    std::string result = token;
    
    // Handle $VAR expansion
    size_t pos = result.find('$');
    while (pos != std::string::npos) {
        size_t end = pos + 1;
        while (end < result.length() && 
               (std::isalnum(result[end]) || result[end] == '_')) {
            end++;
        }
        
        if (end > pos + 1) {
            std::string varName = result.substr(pos + 1, end - pos - 1);
            // For now, just replace with empty string
            // In a real implementation, you'd look up environment variables
            result.replace(pos, end - pos, "");
        }
        
        pos = result.find('$', pos);
    }
    
    return result;
}

void CommandParser::handleQuotes(std::vector<std::string>& tokens) {
    std::vector<std::string> processed;
    
    for (auto& token : tokens) {
        // Remove surrounding quotes if present
        if (token.length() >= 2 && 
            ((token.front() == '"' && token.back() == '"') ||
             (token.front() == '\'' && token.back() == '\''))) {
            token = token.substr(1, token.length() - 2);
        }
        
        processed.push_back(expandVariables(token));
    }
    
    tokens = processed;
}