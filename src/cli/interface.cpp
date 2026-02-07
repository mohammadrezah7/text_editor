#include "interface.h"
#include <iostream>
#include <limits>
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

TextEditorInterface::TextEditorInterface() : isRunning(true) {}

void TextEditorInterface::run() {
    displayWelcome();
    
    while (isRunning) {
        std::cout << "\n> ";
        std::string input;
        std::getline(std::cin, input);
        
        if (input.empty()) {
            continue;
        }
        
        ParsedCommand cmd = CommandParser::parse(input);
        
        if (cmd.type == CommandType::EXIT) {
            std::cout << "Exiting editor. Goodbye!" << std::endl;
            isRunning = false;
            continue;
        }
        
        if (!processCommand(cmd)) {
            showError("Invalid command or parameters. Type 'help' for list of commands.");
        }
    }
}

void TextEditorInterface::displayWelcome() const {
    std::cout << "========================================" << std::endl;
    std::cout << "     Text Editor (CLI Version)" << std::endl;
    std::cout << "     Type 'help' for commands list" << std::endl;
    std::cout << "========================================" << std::endl;
}

void TextEditorInterface::displayHelp() const {
    std::cout << "\nAvailable Commands:" << std::endl;
    std::cout << "  insert <pos> <text>  - Insert text at position" << std::endl;
    std::cout << "  delete <pos> <len>   - Delete text from position" << std::endl;
    std::cout << "  copy <pos> <len>     - Copy text to clipboard" << std::endl;
    std::cout << "  paste <pos>          - Paste from clipboard" << std::endl;
    std::cout << "  cut <pos> <len>      - Cut text to clipboard" << std::endl;
    std::cout << "  undo                 - Undo last operation" << std::endl;
    std::cout << "  redo                 - Redo last undone operation" << std::endl;
    std::cout << "  print                - Display current text" << std::endl;
    std::cout << "  save <filename>      - Save text to file" << std::endl;
    std::cout << "  load <filename>      - Load text from file" << std::endl;
    
    std::cout << "\n--- Search Commands ---" << std::endl;
    std::cout << "  find <text>          - Find first occurrence" << std::endl;
    std::cout << "  findall <text>       - Find all occurrences" << std::endl;
    std::cout << "  replace <old> <new> <all?> - Replace text (0=first, 1/all=all)" << std::endl;
    
    std::cout << "\n--- Clipboard Commands ---" << std::endl;
    std::cout << "  clipboard            - Show clipboard status" << std::endl;
    
    std::cout << "\n--- History Management ---" << std::endl;
    std::cout << "  setlimit <N>         - Set max undo/redo history to N operations" << std::endl;
    std::cout << "  historyinfo          - Show detailed history information" << std::endl;
    std::cout << "  clearhistory         - Clear all undo/redo history" << std::endl;
    std::cout << "  historystats         - Show history statistics" << std::endl;
    std::cout << "  undocount            - Show number of available undo operations" << std::endl;
    std::cout << "  redocount            - Show number of available redo operations" << std::endl;
    
    std::cout << "\n--- Other Commands ---" << std::endl;
    std::cout << "  add <word>           - Add word to dictionary" << std::endl;
    std::cout << "  help                 - Show this help" << std::endl;
    std::cout << "  exit/quit            - Exit editor" << std::endl;
    
    std::cout << "\nCurrent Settings:" << std::endl;
    std::cout << "  Max History Size: " << editor.getMaxHistorySize() << " operations" << std::endl;
    std::cout << "  Available Undo: " << editor.getUndoCount() << " operations" << std::endl;
    std::cout << "  Available Redo: " << editor.getRedoCount() << " operations" << std::endl;
    std::cout << "\nNote: Positions start from 0" << std::endl;
}

void TextEditorInterface::displayCurrentState() const {
    std::cout << "\n--- Current State ---" << std::endl;
    std::cout << "Text: \"" << editor.getText() << "\"" << std::endl;
    std::cout << "Length: " << editor.getText().length() << " characters" << std::endl;
    std::cout << "Undo available: " << (editor.canUndo() ? "Yes" : "No") << std::endl;
    std::cout << "Redo available: " << (editor.canRedo() ? "Yes" : "No") << std::endl;
    std::cout << "Clipboard: " << (editor.isClipboardEmpty() ? "Empty" : "Has content") << std::endl;
}

bool TextEditorInterface::processCommand(const ParsedCommand& cmd) {
    switch (cmd.type) {
        case CommandType::INSERT:
            handleInsert(cmd);
            break;
        case CommandType::ADD:
            handleAdd(cmd);
            break;
        case CommandType::DELETE:
            handleDelete(cmd);
            break;
        case CommandType::COPY:
            handleCopy(cmd);
            break;
        case CommandType::PASTE:
            handlePaste(cmd);
            break;
        case CommandType::CUT:
            handleCut(cmd);
            break;
        case CommandType::UNDO:
            handleUndo();
            break;
        case CommandType::REDO:
            handleRedo();
            break;
        case CommandType::PRINT:
            handlePrint();
            break;
        case CommandType::SAVE:
            handleSave(cmd);
            break;
        case CommandType::LOAD:
            handleLoad(cmd);
            break;
        case CommandType::HELP:
            displayHelp();
            break;
            
        case CommandType::SET_HISTORY_LIMIT:
            handleSetHistoryLimit(cmd);
            break;
        case CommandType::SHOW_HISTORY_INFO:
            handleShowHistoryInfo();
            break;
        case CommandType::CLEAR_HISTORY:
            handleClearHistory();
            break;
        case CommandType::HISTORY_STATS:
            handleHistoryStats();
            break;
        case CommandType::UNDO_COUNT:
            handleUndoCount();
            break;
        case CommandType::REDO_COUNT:
            handleRedoCount();
            break;
            
        case CommandType::FIND:
            handleFind(cmd);
            break;
        case CommandType::FIND_ALL:
            handleFindAll(cmd);
            break;
        case CommandType::REPLACE:
            handleReplace(cmd);
            break;
            
        case CommandType::SHOW_CLIPBOARD:
            handleShowClipboard();
            break;
            
        case CommandType::INVALID:
            return false;
        case CommandType::UNKNOWN:
            showError("Unknown command. Type 'help' for list of commands.");
            return false;
        default:
            return false;
    }
    return true;
}

void TextEditorInterface::handleInsert(const ParsedCommand& cmd) {
    if (editor.insertText(cmd.position, cmd.text)) {
        showSuccess("Text inserted successfully.");
        handlePrint();
        
        std::string insertedText = cmd.text;
        std::string lastWord;
        std::string currentWord;
        
        for (char c : insertedText) {
            if (std::isalpha(c) || c == '\'' || c == '-') {
                currentWord += c;
            } else {
                if (!currentWord.empty()) {
                    lastWord = currentWord;
                    currentWord.clear();
                }
            }
        }
        
        if (!currentWord.empty()) {
            lastWord = currentWord;
        }
        
        if (lastWord.length() >= 2) {
            std::vector<std::string> suggestions = editor.getAutocompleteSuggestions(lastWord);
            
            std::string bestMatch;
            
            for (const auto& suggestion : suggestions) {
                if (suggestion.length() <= lastWord.length()) {
                    continue;
                }
                
                bool validSuggestion = true;
                for (size_t i = 0; i < lastWord.length(); i++) {
                    if (std::tolower(suggestion[i]) != std::tolower(lastWord[i])) {
                        validSuggestion = false;
                        break;
                    }
                }
                
                if (validSuggestion) {
                    bestMatch = suggestion;
                    break;
                }
            }
            
            if (!bestMatch.empty()) {
                std::cout << "\n";
                std::cout << "AUTOCOMPLETE SUGGESTION" << std::endl;
                std::cout << "You typed: \"" << lastWord << "\"" << std::endl;
                std::cout << "Suggested: \"" << bestMatch << "\"" << std::endl;
                std::cout << "" << std::endl;
                
                std::string remaining = bestMatch.substr(lastWord.length());
                std::cout << "To complete:" << std::endl;
                std::cout << "insert " << (cmd.position + lastWord.length()) 
                         << " \"" << remaining << "\"" << std::endl;
                
                std::cout << std::endl;
            }
        }
        
    } else {
        showError("Failed to insert text. Invalid position.");
    }
}

void TextEditorInterface::handleDelete(const ParsedCommand& cmd) {
    if (editor.deleteText(cmd.position, cmd.length)) {
        showSuccess("Text deleted successfully.");
        handlePrint();
    } else {
        showError("Failed to delete text. Invalid position or length.");
    }
}

void TextEditorInterface::handleCopy(const ParsedCommand& cmd) {
    if (editor.copyText(cmd.position, cmd.length)) {
        showSuccess("Text copied to clipboard.");
    } else {
        showError("Failed to copy text. Invalid position or length.");
    }
}

void TextEditorInterface::handlePaste(const ParsedCommand& cmd) {
    if (editor.pasteText(cmd.position)) {
        showSuccess("Text pasted from clipboard.");
        handlePrint();
    } else {
        showError("Failed to paste text. Clipboard is empty or invalid position.");
    }
}

void TextEditorInterface::handleCut(const ParsedCommand& cmd) {
    if (editor.cutText(cmd.position, cmd.length)) {
        showSuccess("Text cut to clipboard successfully.");
        std::cout << "✓ Cut " << cmd.length << " character(s)" << std::endl;
        std::cout << "✓ Text moved to clipboard" << std::endl;
        handlePrint();
    } else {
        showError("Failed to cut text. Invalid position or length.");
    }
}

void TextEditorInterface::handleUndo() {
    if (editor.undo()) {
        showSuccess("Undo successful.");
        handlePrint();
    } else {
        showError("No operations to undo.");
    }
}

void TextEditorInterface::handleRedo() {
    if (editor.redo()) {
        showSuccess("Redo successful.");
        handlePrint();
    } else {
        showError("No operations to redo.");
    }
}

void TextEditorInterface::handlePrint() const {
    std::cout << "\nCurrent Text: \"" << editor.getText() << "\"" << std::endl;
}

void TextEditorInterface::handleAdd(const ParsedCommand& cmd) {
    editor.addWordToDictionary(cmd.text);
    std::cout << "✓ Word \"" << cmd.text << "\" added to dictionary." << std::endl;
}

void TextEditorInterface::handleSave(const ParsedCommand& cmd) {
    if (editor.saveToFile(cmd.filename)) {
        showSuccess("Text saved to file: " + cmd.filename);
    } else {
        showError("Failed to save file.");
    }
}

void TextEditorInterface::handleLoad(const ParsedCommand& cmd) {
    if (editor.loadFromFile(cmd.filename)) {
        showSuccess("Text loaded from file: " + cmd.filename);
        handlePrint();
    } else {
        showError("Failed to load file.");
    }
}

void TextEditorInterface::handleSetHistoryLimit(const ParsedCommand& cmd) {
    if (cmd.length == 0) {
        showError("Invalid limit. Usage: setlimit <N> where N > 0");
        return;
    }
    
    size_t newLimit = cmd.length;
    editor.setMaxHistorySize(newLimit);
    
    showSuccess("History limit set to " + std::to_string(newLimit) + " operations");
    
    std::cout << "\n[IMPACT ANALYSIS]" << std::endl;
    std::cout << "Old undo count: " << editor.getUndoCount() << std::endl;
    
    if (editor.getUndoCount() > newLimit) {
        std::cout << "Note: " << (editor.getUndoCount() - newLimit) 
                  << " oldest operations will be trimmed" << std::endl;
    }
}

void TextEditorInterface::handleShowHistoryInfo() {
    std::cout << "\n" << std::endl;
    std::cout << "              HISTORY MANAGEMENT INFO               " << std::endl;
    std::cout << "" << std::endl;
    
    std::cout << " Configuration:" << std::endl;
    std::cout << "  • Max History Size:      " << editor.getMaxHistorySize() << " operations" << std::endl;
    std::cout << "  • Current Undo Count:    " << editor.getUndoCount() << " / " 
              << editor.getMaxHistorySize() << std::endl;
    std::cout << "  • Current Redo Count:    " << editor.getRedoCount() << " / " 
              << editor.getMaxHistorySize() << std::endl;
    
    std::cout << "\n Statistics:" << std::endl;
    size_t totalOps = editor.getUndoCount() + editor.getRedoCount();
    size_t maxOps = editor.getMaxHistorySize() * 2;
    float usagePercent = (totalOps * 100.0) / maxOps;
    
    std::cout << "  • Total Operations:      " << totalOps << std::endl;
    std::cout << "  • History Usage:         " << std::fixed << std::setprecision(1) 
              << usagePercent << "%" << std::endl;
    std::cout << "  • Available Slots:       " << (maxOps - totalOps) << std::endl;
    
    std::cout << "\n Operations:" << std::endl;
    std::cout << "  • Can Undo:              " << (editor.canUndo() ? " Yes" : " No") << std::endl;
    std::cout << "  • Can Redo:              " << (editor.canRedo() ? " Yes" : " No") << std::endl;
    
    std::cout << "\n Tips:" << std::endl;
    std::cout << "  • Use 'setlimit N' to change history size" << std::endl;
    std::cout << "  • Use 'clearhistory' to reset history" << std::endl;
    std::cout << "  • Oldest operations are automatically trimmed" << std::endl;
    std::cout << "" << std::endl;
}

void TextEditorInterface::handleClearHistory() {
    size_t undoCount = editor.getUndoCount();
    size_t redoCount = editor.getRedoCount();
    
    editor.clearHistory();
    
    showSuccess("History cleared successfully");
    std::cout << "Removed " << undoCount << " undo operations" << std::endl;
    std::cout << "Removed " << redoCount << " redo operations" << std::endl;
    std::cout << "Total cleared: " << (undoCount + redoCount) << " operations" << std::endl;
}

void TextEditorInterface::handleHistoryStats() {
    std::cout << "\nHISTORY STATISTICS" << std::endl;
    std::cout << "" << std::endl;
    
    std::cout << "Undo Stack: " << editor.getUndoCount() << " operations" << std::endl;
    std::cout << "  [";
    int undoBars = (editor.getUndoCount() * 20) / editor.getMaxHistorySize();
    for (int i = 0; i < 20; i++) {
        if (i < undoBars) std::cout << "█";
        else std::cout << "░";
    }
    std::cout << "]" << std::endl;
    
    std::cout << "Redo Stack: " << editor.getRedoCount() << " operations" << std::endl;
    std::cout << "  [";
    int redoBars = (editor.getRedoCount() * 20) / editor.getMaxHistorySize();
    for (int i = 0; i < 20; i++) {
        if (i < redoBars) std::cout << "█";
        else std::cout << "░";
    }
    std::cout << "]" << std::endl;
    
    std::cout << "Max Size:   " << editor.getMaxHistorySize() << " operations per stack" << std::endl;
    std::cout << "" << std::endl;
}

void TextEditorInterface::handleUndoCount() {
    std::cout << "\nUndo Operations Status:" << std::endl;
    std::cout << "  Available undo operations: " << editor.getUndoCount() << std::endl;
    std::cout << "  Maximum possible: " << editor.getMaxHistorySize() << std::endl;
    
    if (editor.canUndo()) {
        std::cout << "  ✓ You can undo the last operation" << std::endl;
    } else {
        std::cout << "  ✗ No operations to undo" << std::endl;
    }
}

void TextEditorInterface::handleRedoCount() {
    std::cout << "\nRedo Operations Status:" << std::endl;
    std::cout << "  Available redo operations: " << editor.getRedoCount() << std::endl;
    std::cout << "  Maximum possible: " << editor.getMaxHistorySize() << std::endl;
    
    if (editor.canRedo()) {
        std::cout << "  ✓ You can redo the last undone operation" << std::endl;
    } else {
        std::cout << "  ✗ No operations to redo" << std::endl;
    }
}

void TextEditorInterface::handleFind(const ParsedCommand& cmd) {
    if (cmd.text.empty()) {
        showError("Search text cannot be empty.");
        return;
    }
    
    std::vector<size_t> positions = editor.searchText(cmd.text, true);
    
    if (!positions.empty()) {
        showSuccess("Found text at position: " + std::to_string(positions[0]));
        
        std::string content = editor.getText();
        size_t pos = positions[0];
        size_t start = (pos > 10) ? pos - 10 : 0;
        size_t end = std::min(pos + cmd.text.length() + 10, content.length());
        
        std::cout << "\nContext: ..." << content.substr(start, end - start) << "..." << std::endl;
        std::cout << "           ";
        for (size_t i = start; i < pos; i++) std::cout << " ";
        std::cout << "^" << std::string(cmd.text.length() - 1, '~') << std::endl;
    } else {
        showError("Text not found: \"" + cmd.text + "\"");
    }
}

void TextEditorInterface::handleFindAll(const ParsedCommand& cmd) {
    if (cmd.text.empty()) {
        showError("Search text cannot be empty.");
        return;
    }
    
    std::vector<size_t> positions = editor.searchText(cmd.text, true);
    
    if (!positions.empty()) {
        showSuccess("Found " + std::to_string(positions.size()) + " occurrence(s)");
        
        std::cout << "\nPositions: ";
        for (size_t i = 0; i < std::min(positions.size(), (size_t)10); i++) {
            if (i > 0) std::cout << ", ";
            std::cout << positions[i];
        }
        if (positions.size() > 10) {
            std::cout << ", ... (" << (positions.size() - 10) << " more)";
        }
        std::cout << std::endl;
    } else {
        showError("Text not found: \"" + cmd.text + "\"");
    }
}

void TextEditorInterface::handleReplace(const ParsedCommand& cmd) {
    if (cmd.text.empty()) {
        showError("Text to replace cannot be empty.");
        return;
    }
    
    bool replaceAll = (cmd.length == 1);
    
    if (replaceAll) {
        std::vector<size_t> positions = editor.searchText(cmd.text, true);
        if (positions.empty()) {
            showError("Text not found for replacement: \"" + cmd.text + "\"");
            return;
        }
        
        int count = 0;
        for (auto it = positions.rbegin(); it != positions.rend(); ++it) {
            editor.deleteText(*it, cmd.text.length());
            editor.insertText(*it, cmd.replacement);
            count++;
        }
        
        showSuccess("Replaced " + std::to_string(count) + " occurrence(s)");
        std::cout << "  Old: \"" << cmd.text << "\"" << std::endl;
        std::cout << "  New: \"" << cmd.replacement << "\"" << std::endl;
        handlePrint();
    } else {
        std::vector<size_t> positions = editor.searchText(cmd.text, true);
        if (positions.empty()) {
            showError("Text not found: \"" + cmd.text + "\"");
            return;
        }
        
        size_t pos = positions[0];
        editor.deleteText(pos, cmd.text.length());
        editor.insertText(pos, cmd.replacement);
        
        showSuccess("Replaced text at position " + std::to_string(pos));
        handlePrint();
    }
}

void TextEditorInterface::handleShowClipboard() {
    std::cout << "\n" << std::endl;
    std::cout << "CLIPBOARD STATUS" << std::endl;
    std::cout << "" << std::endl;
    
    std::cout << "Clipboard Functionality:" << std::endl;
    std::cout << "Copy:     copy <position> <length>" << std::endl;
    std::cout << "Paste:    paste <position>" << std::endl;
    std::cout << "Cut:      cut <position> <length>" << std::endl;
    std::cout << std::endl;
    
    std::cout << "Tip: Use 'copy' or 'cut' first, then 'paste' to use clipboard" << std::endl;
    std::cout << "" << std::endl;
    
    showInfo("Clipboard operations are fully functional via copy/paste/cut commands");
}

void TextEditorInterface::showError(const std::string& message) const {
    std::cout << "[ERROR] " << message << std::endl;
}

void TextEditorInterface::showSuccess(const std::string& message) const {
    std::cout << "[SUCCESS] " << message << std::endl;
}

void TextEditorInterface::showInfo(const std::string& message) const {
    std::cout << "[INFO] " << message << std::endl;
}