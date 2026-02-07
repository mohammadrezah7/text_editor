#include "document.h"
#include <algorithm>
#include <iostream>
#include <fstream>
#include <cctype>

Document::Document(size_t maxUndoRedo) 
    : maxHistorySize(maxUndoRedo) {
    content = "";
    clipboard = "";
    loadDefaultDictionary(); // بارگذاری دیکشنری پیش‌فرض
}

// --- ---

bool Document::insert(size_t position, const std::string& text) {
    if (!isValidPosition(position) && position != content.length()) {
        return false;
    }
    
    if (text.empty()) {
        return true; // درج متن خالی OK است
    }
    
    // ذخیره برای undo
    addToUndoHistory(HistoryEntry::Type::INSERT, position, text, text.length());
    
    // انجام درج
    content.insert(position, text);
    
    // پاک کردن redo history بعد از عملیات جدید
    redoHistory.clear();
    
    return true;
}

bool Document::remove(size_t position, size_t length) {
    if (!isValidRange(position, length)) {
        return false;
    }
    
    // استخراج متن حذف شده برای undo
    std::string deletedText = content.substr(position, length);
    
    // ذخیره برای undo
    addToUndoHistory(HistoryEntry::Type::DELETE, position, deletedText, length);
    
    // انجام حذف
    content.erase(position, length);
    
    // پاک کردن redo history
    redoHistory.clear();
    
    return true;
}

std::string Document::copy(size_t position, size_t length) const {
    if (!isValidRange(position, length)) {
        return "";
    }
    return content.substr(position, length);
}

// --- undo/redo اجباری ---

bool Document::undo() {
    if (!canUndo()) {
        return false;
    }
    
    HistoryEntry lastAction = undoHistory.back();
    undoHistory.pop_back();
    
    // اجرای معکوس عمل
    switch (lastAction.type) {
        case HistoryEntry::Type::INSERT:
            // معکوس INSERT = DELETE
            content.erase(lastAction.position, lastAction.length);
            break;
            
        case HistoryEntry::Type::DELETE:
            // معکوس DELETE = INSERT
            content.insert(lastAction.position, lastAction.text);
            break;
            
        case HistoryEntry::Type::PASTE:
            // معکوس PASTE = DELETE
            content.erase(lastAction.position, lastAction.length);
            break;
    }
    
    // اضافه به redo history
    redoHistory.push_back(lastAction);
    
    return true;
}

bool Document::redo() {
    if (!canRedo()) {
        return false;
    }
    
    HistoryEntry lastUndone = redoHistory.back();
    redoHistory.pop_back();
    
    // اجرای مجدد عمل
    switch (lastUndone.type) {
        case HistoryEntry::Type::INSERT:
            content.insert(lastUndone.position, lastUndone.text);
            break;
            
        case HistoryEntry::Type::DELETE:
            content.erase(lastUndone.position, lastUndone.length);
            break;
            
        case HistoryEntry::Type::PASTE:
            content.insert(lastUndone.position, lastUndone.text);
            break;
    }
    
    // اضافه به undo history
    undoHistory.push_back(lastUndone);
    
    return true;
}

bool Document::canUndo() const {
    return !undoHistory.empty();
}

bool Document::canRedo() const {
    return !redoHistory.empty();
}

// --- clipboard ---

void Document::copyToClipboard(size_t position, size_t length) {
    if (isValidRange(position, length)) {
        clipboard = content.substr(position, length);
    }
}

bool Document::pasteFromClipboard(size_t position) {
    if (clipboard.empty()) {
        return false;
    }
    
    if (!isValidPosition(position) && position != content.length()) {
        return false;
    }
    
    // ذخیره برای undo
    addToUndoHistory(HistoryEntry::Type::PASTE, position, clipboard, clipboard.length());
    
    // انجام paste
    content.insert(position, clipboard);
    
    // پاک کردن redo history
    redoHistory.clear();
    
    return true;
}

std::string Document::getClipboardContent() const {
    return clipboard;
}

// --- نمایش اجباری ---

std::string Document::getContent() const {
    return content;
}

size_t Document::getLength() const {
    return content.length();
}

void Document::print() const {
    std::cout << "Document Content (" << content.length() << " chars):" << std::endl;
    std::cout << "----------------------------------------" << std::endl;
    std::cout << content << std::endl;
    std::cout << "----------------------------------------" << std::endl;
}

// --- اعتبارسنجی اجباری ---

bool Document::isValidPosition(size_t position) const {
    return position <= content.length();
}

bool Document::isValidRange(size_t position, size_t length) const {
    return position < content.length() && 
           position + length <= content.length();
}

// --- مدیریت متن اجباری ---

void Document::clear() {
    content.clear();
    undoHistory.clear();
    redoHistory.clear();
    clipboard.clear();
}

void Document::setContent(const std::string& newContent) {
    content = newContent;
    undoHistory.clear();
    redoHistory.clear();
}

// --- امتیازی: محدودسازی تاریخچه ---

void Document::setMaxHistorySize(size_t size) {
    maxHistorySize = size;
    trimHistoryIfNeeded();
}

size_t Document::getMaxHistorySize() const {
    return maxHistorySize;
}

size_t Document::getUndoCount() const {
    return undoHistory.size();
}

size_t Document::getRedoCount() const {
    return redoHistory.size();
}

void Document::clearHistory() {
    undoHistory.clear();
    redoHistory.clear();
}

// --- امتیازی: Autocomplete ---

std::vector<std::string> Document::getAutocompleteSuggestions(const std::string& prefix) const {
    std::vector<std::string> suggestions;
    
    if (prefix.empty()) {
        return suggestions;
    }
    
    // جستجوی کلمات در دیکشنری که با prefix شروع می‌شوند
    for (const auto& word : dictionary) {
        if (word.length() >= prefix.length()) {
            if (word.compare(0, prefix.length(), prefix) == 0) {
                suggestions.push_back(word);
            }
        }
    }
    
    // محدود کردن تعداد پیشنهادها
    const size_t MAX_SUGGESTIONS = 5;
    if (suggestions.size() > MAX_SUGGESTIONS) {
        suggestions.resize(MAX_SUGGESTIONS);
    }
    
    return suggestions;
}

void Document::learnWord(const std::string& word) {
    if (word.empty()) {
        return;
    }
    
    // فقط کلمات با حروف الفبا
    bool isValidWord = true;
    for (char c : word) {
        if (!std::isalpha(c)) {
            isValidWord = false;
            break;
        }
    }
    
    if (isValidWord && !isWordInDictionary(word)) {
        dictionary.push_back(word);
        // می‌توانید sort کنید برای جستجوی دودویی
        std::sort(dictionary.begin(), dictionary.end());
    }
}

// --- متدهای خصوصی ---

void Document::addToUndoHistory(HistoryEntry::Type type, size_t position, 
                               const std::string& text, size_t length) {
    HistoryEntry entry;
    entry.type = type;
    entry.position = position;
    entry.text = text;
    entry.length = length;
    
    undoHistory.push_back(entry);
    trimHistoryIfNeeded();
}

void Document::trimHistoryIfNeeded() {
    // محدودسازی تاریخچه طبق N
    if (undoHistory.size() > maxHistorySize) {
        // حذف قدیمی‌ترین عناصر
        undoHistory.erase(undoHistory.begin(), 
                         undoHistory.begin() + (undoHistory.size() - maxHistorySize));
    }
    
    if (redoHistory.size() > maxHistorySize) {
        redoHistory.erase(redoHistory.begin(), 
                         redoHistory.begin() + (redoHistory.size() - maxHistorySize));
    }
}

void Document::loadDefaultDictionary() {
    // دیکشنری اولیه فارسی/انگلیسی
    std::vector<std::string> defaultWords = {
        "hello", "world", "program", "computer", "university",
        "project", "editor", "text", "data", "structure",
        "insert", "delete", "copy", "paste", "undo", "redo",
        "file", "open", "save", "edit", "format"
    };
    
    dictionary = defaultWords;
    std::sort(dictionary.begin(), dictionary.end());
}

bool Document::isWordInDictionary(const std::string& word) const {
    return std::find(dictionary.begin(), dictionary.end(), word) != dictionary.end();
}