#ifndef INTERFACE_H
#define INTERFACE_H

#include "../core/editor.h"
#include "command.h"
#include <string>
#include <iomanip>

class TextEditorInterface {
private:
    Editor editor;
    bool isRunning;
    
public:
    TextEditorInterface();
    void run();
    
private:
    void displayWelcome() const;
    void displayHelp() const;
    void displayCurrentState() const;
    
    bool processCommand(const ParsedCommand& cmd);
    void handleInsert(const ParsedCommand& cmd);
    void handleDelete(const ParsedCommand& cmd);
    void handleCopy(const ParsedCommand& cmd);
    void handlePaste(const ParsedCommand& cmd);
    void handleCut(const ParsedCommand& cmd);
    void handleUndo();
    void handleRedo();
    void handlePrint() const;
    void handleSave(const ParsedCommand& cmd);
    void handleLoad(const ParsedCommand& cmd);
    void handleAdd(const ParsedCommand& cmd);
    
    // توابع مدیریت تاریخچه
    void handleSetHistoryLimit(const ParsedCommand& cmd);
    void handleShowHistoryInfo();
    void handleClearHistory();
    void handleHistoryStats();
    void handleUndoCount();
    void handleRedoCount();
    
    // توابع  جستجو
    void handleFind(const ParsedCommand& cmd);
    void handleFindAll(const ParsedCommand& cmd);
    void handleReplace(const ParsedCommand& cmd);
    
    // تابع  نمایش clipboard
    void handleShowClipboard();
    
    void showError(const std::string& message) const;
    void showSuccess(const std::string& message) const;
    void showInfo(const std::string& message) const;
};

#endif // INTERFACE_H