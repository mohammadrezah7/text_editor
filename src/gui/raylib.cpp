// src/gui/raylib_editor.cpp
#include <raylib.h>
#include <string>
#include <vector>
#include <algorithm>
#include <sstream>
#include <fstream>
#include "../core/editor.h"        // کلاس اصلی شما
#include "../core/action.h"        // برای استفاده از ActionType
#include "../core/history_manager.h" // برای دسترسی به تاریخچه

class RaylibEditor : public Editor {  // 🆕 ارث‌بری از Editor اصلی
private:
    // متغیرهای گرافیکی Raylib
    Camera2D camera;
    std::string guiTextInput;
    std::string statusMessage;
    float statusTimer;
    
    // حالت‌های GUI
    enum class GuiMode { EDIT, COMMAND, SEARCH } currentGuiMode;
    
    // مولفه‌های رابط
    Rectangle textArea;
    Rectangle commandBox;
    Rectangle statusBar;
    
    // نمایش خطوط
    std::vector<std::string> displayLines;
    int cursorLine;
    int cursorColumn;
    
    // جستجو
    std::vector<size_t> searchResults;
    
public:
    RaylibEditor(size_t maxHistory = 100) 
        : Editor(maxHistory),  // 🆕 فراخوانی سازنده والد
          currentGuiMode(GuiMode::EDIT),
          cursorLine(0), cursorColumn(0),
          statusTimer(0) {
        
        // تنظیمات اولیه GUI
        guiTextInput = "";
        statusMessage = "GUI Text Editor Ready";
    }
    
    void runGUI() {
        const int screenWidth = 1200;
        const int screenHeight = 700;
        
        InitWindow(screenWidth, screenHeight, "Text Editor - GUI Mode");
        SetTargetFPS(60);
        
        // تنظیم مناطق
        textArea = { 50, 50, screenWidth - 100, screenHeight - 150 };
        commandBox = { 50, screenHeight - 80, screenWidth - 100, 30 };
        statusBar = { 0, screenHeight - 30, screenWidth, 30 };
        
        camera = { 0 };
        camera.zoom = 1.0f;
        
        // بارگذاری متن اولیه از Editor
        updateDisplayLines();
        
        while (!WindowShouldClose()) {
            // 🆕 استفاده از متدهای به‌روزرسانی Editor
            processGUIInput();
            updateDisplayLines();
            
            // رسم
            BeginDrawing();
            ClearBackground(Color{20, 20, 30, 255});
            
            drawTextArea();
            drawStatusBar();
            drawCommandBox();
            
            EndDrawing();
        }
        
        CloseWindow();
    }
    
private:
    // 🆕 متدهای که با core شما کار می‌کنند
    
    void processGUIInput() {
        // ورودی‌های کیبورد
        if (IsKeyPressed(KEY_ESCAPE)) {
            currentGuiMode = GuiMode::EDIT;
            guiTextInput.clear();
        }
        
        if (IsKeyPressed(KEY_COLON) && currentGuiMode == GuiMode::EDIT) {
            currentGuiMode = GuiMode::COMMAND;
            guiTextInput.clear();
        }
        
        if (IsKeyPressed(KEY_SLASH) && currentGuiMode == GuiMode::EDIT) {
            currentGuiMode = GuiMode::SEARCH;
            guiTextInput.clear();
        }
        
        // پردازش بر اساس حالت
        switch (currentGuiMode) {
            case GuiMode::EDIT:
                handleEditInput();
                break;
            case GuiMode::COMMAND:
                handleCommandInput();
                break;
            case GuiMode::SEARCH:
                handleSearchInput();
                break;
        }
    }
    
    void handleEditInput() {
        // حرکت مکان‌نما
        if (IsKeyPressed(KEY_LEFT)) cursorColumn = std::max(0, cursorColumn - 1);
        if (IsKeyPressed(KEY_RIGHT)) cursorColumn = std::min((int)displayLines[cursorLine].length(), cursorColumn + 1);
        if (IsKeyPressed(KEY_UP)) cursorLine = std::max(0, cursorLine - 1);
        if (IsKeyPressed(KEY_DOWN)) cursorLine = std::min((int)displayLines.size() - 1, cursorLine + 1);
        
        // درج کاراکتر
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 126) {
                std::string charStr(1, (char)key);
                size_t globalPos = getGlobalCursorPosition();
                
                // 🆕 استفاده از متد insertText از کلاس Editor
                if (Editor::insertText(globalPos, charStr)) {
                    cursorColumn++;
                    statusMessage = "Inserted: " + charStr;
                    
                    // 🆕 به‌روزرسانی autocomplete از Editor
                    std::string currentWord = getWordAtCursor();
                    if (currentWord.length() >= 2) {
                        auto suggestions = Editor::getAutocompleteSuggestions(currentWord);
                        if (!suggestions.empty()) {
                            statusMessage = "Suggestions available for: " + currentWord;
                        }
                    }
                }
            }
            key = GetCharPressed();
        }
        
        // کلیدهای ویژه
        if (IsKeyPressed(KEY_ENTER)) {
            size_t globalPos = getGlobalCursorPosition();
            if (Editor::insertText(globalPos, "\n")) {
                cursorLine++;
                cursorColumn = 0;
            }
        }
        
        if (IsKeyPressed(KEY_BACKSPACE)) {
            if (cursorColumn > 0) {
                size_t globalPos = getGlobalCursorPosition();
                if (Editor::deleteText(globalPos - 1, 1)) {
                    cursorColumn--;
                }
            }
        }
        
        if (IsKeyPressed(KEY_DELETE)) {
            size_t globalPos = getGlobalCursorPosition();
            Editor::deleteText(globalPos, 1);
        }
        
        // میانبرهای undo/redo
        if (IsKeyDown(KEY_LEFT_CONTROL)) {
            if (IsKeyPressed(KEY_Z)) {
                if (Editor::undo()) {
                    statusMessage = "Undo performed";
                }
            }
            if (IsKeyPressed(KEY_Y)) {
                if (Editor::redo()) {
                    statusMessage = "Redo performed";
                }
            }
            if (IsKeyPressed(KEY_S)) {
                if (Editor::saveToFile("document.txt")) {
                    statusMessage = "File saved";
                }
            }
            if (IsKeyPressed(KEY_C)) {
                // 🆕 استفاده از copyText از Editor
                size_t globalPos = getGlobalCursorPosition();
                std::string word = getWordAtCursor();
                if (!word.empty()) {
                    Editor::copyText(globalPos - word.length(), word.length());
                    statusMessage = "Copied: " + word;
                }
            }
            if (IsKeyPressed(KEY_V)) {
                size_t globalPos = getGlobalCursorPosition();
                if (Editor::pasteText(globalPos)) {
                    statusMessage = "Pasted from clipboard";
                }
            }
        }
    }
    
    void handleCommandInput() {
        // ورود متن دستور
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 126) {
                guiTextInput += (char)key;
            }
            key = GetCharPressed();
        }
        
        if (IsKeyPressed(KEY_BACKSPACE) && !guiTextInput.empty()) {
            guiTextInput.pop_back();
        }
        
        // اجرای دستور
        if (IsKeyPressed(KEY_ENTER)) {
            executeGUICommand(guiTextInput);
            guiTextInput.clear();
            currentGuiMode = GuiMode::EDIT;
        }
    }
    
    void executeGUICommand(const std::string& cmd) {
        // 🆕 استفاده از متدهای Editor برای اجرای دستورات
        if (cmd == "w" || cmd == "write") {
            if (Editor::saveToFile("output.txt")) {
                statusMessage = "File saved as output.txt";
            }
        } else if (cmd.find("save ") == 0) {
            std::string filename = cmd.substr(5);
            if (Editor::saveToFile(filename)) {
                statusMessage = "File saved as " + filename;
            }
        } else if (cmd.find("load ") == 0) {
            std::string filename = cmd.substr(5);
            if (Editor::loadFromFile(filename)) {
                statusMessage = "File loaded: " + filename;
                updateDisplayLines();
            }
        } else if (cmd == "undo") {
            if (Editor::undo()) {
                statusMessage = "Undo performed";
                updateDisplayLines();
            }
        } else if (cmd == "redo") {
            if (Editor::redo()) {
                statusMessage = "Redo performed";
                updateDisplayLines();
            }
        } else if (cmd == "clear") {
            Editor::clear();
            updateDisplayLines();
            statusMessage = "Document cleared";
        } else {
            statusMessage = "Unknown command: " + cmd;
        }
    }
    
    void handleSearchInput() {
        // مشابه handleCommandInput اما برای جستجو
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= 32 && key <= 126) {
                guiTextInput += (char)key;
            }
            key = GetCharPressed();
        }
        
        if (IsKeyPressed(KEY_BACKSPACE) && !guiTextInput.empty()) {
            guiTextInput.pop_back();
        }
        
        if (IsKeyPressed(KEY_ENTER)) {
            // 🆕 استفاده از searchText از Editor
            searchResults = Editor::searchText(guiTextInput, true);
            
            if (!searchResults.empty()) {
                statusMessage = "Found " + std::to_string(searchResults.size()) + " occurrences";
                // پرش به اولین نتیجه
                jumpToSearchResult(0);
            } else {
                statusMessage = "No results found for: " + guiTextInput;
            }
            
            guiTextInput.clear();
            currentGuiMode = GuiMode::EDIT;
        }
    }
    
    // 🆕 متدهای کمکی برای تبدیل موقعیت‌ها
    
    size_t getGlobalCursorPosition() const {
        size_t pos = 0;
        for (int i = 0; i < cursorLine; i++) {
            pos += displayLines[i].length() + 1; // +1 برای newline
        }
        pos += cursorColumn;
        return pos;
    }
    
    void jumpToSearchResult(size_t index) {
        if (index < searchResults.size()) {
            size_t pos = searchResults[index];
            // تبدیل موقعیت global به خط/ستون
            cursorLine = 0;
            cursorColumn = 0;
            
            std::string fullText = Editor::getText();
            for (size_t i = 0; i < pos && i < fullText.length(); i++) {
                if (fullText[i] == '\n') {
                    cursorLine++;
                    cursorColumn = 0;
                } else {
                    cursorColumn++;
                }
            }
        }
    }
    
    std::string getWordAtCursor() const {
        if (cursorLine >= displayLines.size()) return "";
        
        const std::string& line = displayLines[cursorLine];
        if (cursorColumn == 0 || cursorColumn > line.length()) return "";
        
        // پیدا کردن کلمه در موقعیت مکان‌نما
        int start = cursorColumn - 1;
        while (start >= 0 && std::isalpha(line[start])) start--;
        start++;
        
        int end = cursorColumn;
        while (end < (int)line.length() && std::isalpha(line[end])) end++;
        
        if (start < end) {
            return line.substr(start, end - start);
        }
        
        return "";
    }
    
    void updateDisplayLines() {
        // 🆕 گرفتن متن از Editor اصلی
        std::string fullText = Editor::getText();
        displayLines.clear();
        
        std::stringstream ss(fullText);
        std::string line;
        
        while (std::getline(ss, line)) {
            displayLines.push_back(line);
        }
        
        // تطبیق موقعیت مکان‌نما
        if (cursorLine >= displayLines.size()) {
            cursorLine = displayLines.empty() ? 0 : displayLines.size() - 1;
        }
        if (cursorColumn > displayLines[cursorLine].length()) {
            cursorColumn = displayLines[cursorLine].length();
        }
    }
    
    // متدهای رسم (مشابه قبل اما ساده‌تر)
    void drawTextArea() {
        DrawRectangleRec(textArea, Color{25, 25, 35, 255});
        DrawRectangleLinesEx(textArea, 2, Color{60, 60, 80, 255});
        
        // رسم متن
        float y = textArea.y + 10;
        for (size_t i = 0; i < displayLines.size() && y < textArea.y + textArea.height; i++) {
            // هایلایت خط فعلی
            if (i == cursorLine) {
                DrawRectangle(textArea.x + 5, y - 2, textArea.width - 10, 25, 
                            Color{40, 40, 60, 100});
            }
            
            // رسم خط
            DrawText(displayLines[i].c_str(), textArea.x + 10, y, 20, 
                    i == cursorLine ? Color{220, 240, 255, 255} : Color{180, 180, 200, 255});
            y += 25;
        }
        
        // رسم مکان‌نما
        if ((int)(GetTime() * 2) % 2 == 0) {
            float cursorX = textArea.x + 10 + MeasureText(
                displayLines[cursorLine].substr(0, cursorColumn).c_str(), 20);
            float cursorY = textArea.y + 10 + cursorLine * 25;
            DrawRectangle(cursorX, cursorY, 2, 20, Color{100, 180, 255, 255});
        }
    }
    
    void drawStatusBar() {
        DrawRectangleRec(statusBar, Color{30, 30, 45, 255});
        
        // اطلاعات وضعیت از Editor
        std::string info = "Lines: " + std::to_string(displayLines.size()) + 
                          " | Undo: " + std::string(Editor::canUndo() ? "✓" : "✗") +
                          " | Redo: " + std::string(Editor::canRedo() ? "✓" : "✗");
        
        DrawText(info.c_str(), 10, statusBar.y + 5, 18, Color{200, 200, 220, 255});
        DrawText(statusMessage.c_str(), statusBar.width / 2 - MeasureText(statusMessage.c_str(), 18)/2, 
                statusBar.y + 5, 18, Color{100, 255, 150, 255});
        
        std::string posInfo = "Ln " + std::to_string(cursorLine + 1) + 
                             ", Col " + std::to_string(cursorColumn + 1);
        DrawText(posInfo.c_str(), statusBar.width - 100, statusBar.y + 5, 18, 
                Color{150, 200, 255, 255});
    }
    
    void drawCommandBox() {
        if (currentGuiMode != GuiMode::EDIT) {
            DrawRectangleRec(commandBox, Color{40, 40, 60, 255});
            DrawRectangleLinesEx(commandBox, 2, Color{100, 180, 255, 255});
            
            std::string prompt = (currentGuiMode == GuiMode::COMMAND) ? ":" : "/";
            std::string displayText = prompt + guiTextInput;
            
            DrawText(displayText.c_str(), commandBox.x + 10, commandBox.y + 5, 20, 
                    Color{220, 220, 240, 255});
        }
    }
};

// تابع اصلی
int main() {
    // 🆕 ایجاد یک نمونه از RaylibEditor که از Editor ارث‌بری می‌کند
    RaylibEditor guiEditor(100); // تاریخچه ۱۰۰ عملیات
    
    // 🆕 می‌توانیم از قابلیت‌های Editor استفاده کنیم
    guiEditor.addWordToDictionary("hello");
    guiEditor.addWordToDictionary("world");
    guiEditor.addWordToDictionary("editor");
    
    guiEditor.runGUI();
    
    return 0;
}