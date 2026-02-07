#include "command.h"
#include <sstream>
#include <algorithm>
#include <cctype>

ParsedCommand CommandParser::parse(const std::string& input) {
    ParsedCommand result;
    result.type = CommandType::UNKNOWN;
    
    if (input.empty()) {
        result.type = CommandType::INVALID;
        return result;
    }
    
    std::vector<std::string> tokens = split(input, ' ');
    if (tokens.empty()) {
        result.type = CommandType::INVALID;
        return result;
    }
    
    std::string commandStr = tokens[0];
    std::transform(commandStr.begin(), commandStr.end(), commandStr.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    
    result.type = getCommandType(commandStr);
    
    switch (result.type) {
        case CommandType::INSERT:
            if (tokens.size() >= 3 && validateInsert(tokens)) {
                result.position = std::stoull(tokens[1]);
                result.text = "";
                for (size_t i = 2; i < tokens.size(); i++) {
                    if (i > 2) result.text += " ";
                    result.text += tokens[i];
                }
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::DELETE:
            if (tokens.size() == 3 && validateDelete(tokens)) {
                result.position = std::stoull(tokens[1]);
                result.length = std::stoull(tokens[2]);
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::COPY:
            if (tokens.size() == 3 && validateCopy(tokens)) {
                result.position = std::stoull(tokens[1]);
                result.length = std::stoull(tokens[2]);
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::CUT:
            if (tokens.size() == 3 && validateDelete(tokens)) {
                result.position = std::stoull(tokens[1]);
                result.length = std::stoull(tokens[2]);
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::PASTE:
            if (tokens.size() == 2 && isNumber(tokens[1])) {
                result.position = std::stoull(tokens[1]);
            } else if (tokens.size() == 1) {
                result.position = 0;
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::ADD:
            if (tokens.size() == 2) {
                result.text = tokens[1];
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::SET_HISTORY_LIMIT:
            if (tokens.size() == 2 && isNumber(tokens[1])) {
                result.length = std::stoull(tokens[1]);
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::SHOW_HISTORY_INFO:
        case CommandType::CLEAR_HISTORY:
        case CommandType::HISTORY_STATS:
        case CommandType::UNDO_COUNT:
        case CommandType::REDO_COUNT:
        case CommandType::SHOW_CLIPBOARD:
            if (tokens.size() == 1) {
                // دستورات بدون پارامتر
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::FIND:
        case CommandType::FIND_ALL:
            if (tokens.size() == 2) {
                result.text = tokens[1];
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::REPLACE:
            if (tokens.size() == 4) {
                result.text = tokens[1];
                result.replacement = tokens[2];
                result.length = (tokens[3] == "all" || tokens[3] == "1") ? 1 : 0;
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::UNDO:
        case CommandType::REDO:
        case CommandType::PRINT:
        case CommandType::HELP:
        case CommandType::EXIT:
            if (tokens.size() != 1) {
                result.type = CommandType::INVALID;
            }
            break;
            
        case CommandType::SAVE:
        case CommandType::LOAD:
            if (tokens.size() == 2) {
                result.filename = tokens[1];
            } else {
                result.type = CommandType::INVALID;
            }
            break;
            
        default:
            result.type = CommandType::UNKNOWN;
            break;
    }
    
    return result;
}

CommandType CommandParser::getCommandType(const std::string& cmd) {
    if (cmd == "insert") return CommandType::INSERT;
    if (cmd == "add") return CommandType::ADD;
    if (cmd == "delete") return CommandType::DELETE;
    if (cmd == "copy") return CommandType::COPY;
    if (cmd == "paste") return CommandType::PASTE;
    if (cmd == "cut") return CommandType::CUT;
    if (cmd == "undo") return CommandType::UNDO;
    if (cmd == "redo") return CommandType::REDO;
    if (cmd == "print") return CommandType::PRINT;
    if (cmd == "save") return CommandType::SAVE;
    if (cmd == "load") return CommandType::LOAD;
    if (cmd == "help") return CommandType::HELP;
    if (cmd == "exit" || cmd == "quit") return CommandType::EXIT;
    
    // دستورات مدیریت تاریخچه
    if (cmd == "setlimit" || cmd == "historylimit" || cmd == "limithistory") 
        return CommandType::SET_HISTORY_LIMIT;
    if (cmd == "historyinfo" || cmd == "infohistory" || cmd == "history") 
        return CommandType::SHOW_HISTORY_INFO;
    if (cmd == "clearhistory" || cmd == "clearh" || cmd == "historyclear") 
        return CommandType::CLEAR_HISTORY;
    if (cmd == "historystats" || cmd == "statshistory" || cmd == "hstats") 
        return CommandType::HISTORY_STATS;
    if (cmd == "undocount" || cmd == "countundo" || cmd == "undos") 
        return CommandType::UNDO_COUNT;
    if (cmd == "redocount" || cmd == "countredo" || cmd == "redos") 
        return CommandType::REDO_COUNT;
    
    // دستورات جستجو
    if (cmd == "find" || cmd == "search") return CommandType::FIND;
    if (cmd == "findall" || cmd == "searchall") return CommandType::FIND_ALL;
    if (cmd == "replace") return CommandType::REPLACE;
    
    // دستور نمایش clipboard
    if (cmd == "clipboard" || cmd == "showclipboard" || cmd == "clip") 
        return CommandType::SHOW_CLIPBOARD;
    
    return CommandType::UNKNOWN;
}

bool CommandParser::validateInsert(const std::vector<std::string>& tokens) {
    return tokens.size() >= 3 && isNumber(tokens[1]);
}

bool CommandParser::validateDelete(const std::vector<std::string>& tokens) {
    return isNumber(tokens[1]) && isNumber(tokens[2]);
}

bool CommandParser::validateCopy(const std::vector<std::string>& tokens) {
    return isNumber(tokens[1]) && isNumber(tokens[2]);
}

std::vector<std::string> CommandParser::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    
    while (std::getline(ss, token, delimiter)) {
        if (!token.empty()) {
            tokens.push_back(token);
        }
    }
    
    return tokens;
}

bool CommandParser::isNumber(const std::string& str) {
    if (str.empty()) return false;
    
    for (char c : str) {
        if (!std::isdigit(c)) return false;
    }
    
    return true;
}