#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <vector>

enum class CommandType {
    INSERT,
    DELETE,
    COPY,
    PASTE,
    CUT,
    UNDO,
    REDO,
    PRINT,
    SAVE,
    LOAD,
    HELP,
    EXIT,
    ADD,
    
    // دستورات مدیریت تاریخچه
    SET_HISTORY_LIMIT,
    SHOW_HISTORY_INFO,
    CLEAR_HISTORY,
    HISTORY_STATS,
    UNDO_COUNT,
    REDO_COUNT,
    
    // دستورات  جستجو
    FIND,
    FIND_ALL,
    REPLACE,
    
    // دستور نمایش clipboard
    SHOW_CLIPBOARD,
    
    UNKNOWN,
    INVALID
};

struct ParsedCommand {
    CommandType type;
    size_t position;
    size_t length;
    std::string text;
    std::string filename;
    std::string replacement;  // برای دستور replace
    
    ParsedCommand() : type(CommandType::UNKNOWN), position(0), length(0) {}
};

class CommandParser {
public:
    static ParsedCommand parse(const std::string& input);
    
private:
    static CommandType getCommandType(const std::string& cmd);
    static bool validateInsert(const std::vector<std::string>& tokens);
    static bool validateDelete(const std::vector<std::string>& tokens);
    static bool validateCopy(const std::vector<std::string>& tokens);
    static std::vector<std::string> split(const std::string& str, char delimiter);
    static bool isNumber(const std::string& str);
};

#endif