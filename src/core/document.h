#ifndef DOCUMENT_H
#define DOCUMENT_H

#include <string>
#include <vector>
#include <memory>
#include <fstream>

class Document {
private:
    std::string content;
    
    struct HistoryEntry {
        enum class Type { INSERT, DELETE, PASTE } type;
        size_t position;
        std::string text;
        size_t length;
    };
    
    std::vector<HistoryEntry> undoHistory;
    std::vector<HistoryEntry> redoHistory;
    size_t maxHistorySize;
    
public:
    Document(size_t maxUndoRedo = 100);
    
    // --- عملیات اصلی ---
    bool insert(size_t position, const std::string& text);
    bool remove(size_t position, size_t length);
    std::string copy(size_t position, size_t length) const;
    
    // --- undo/redo ---
    bool undo();
    bool redo();
    bool canUndo() const;
    bool canRedo() const;
    
    // --- clipboard ---
    void copyToClipboard(size_t position, size_t length);
    bool pasteFromClipboard(size_t position);
    std::string getClipboardContent() const;
    
    // --- نمایش ---
    std::string getContent() const;
    size_t getLength() const;
    void print() const;
    
    // --- اعتبارسنجی ---
    bool isValidPosition(size_t position) const;
    bool isValidRange(size_t position, size_t length) const;
    
    // --- مدیریت متن ---
    void clear();
    void setContent(const std::string& newContent);
    
    // --- مدیریت فایل ---
    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        std::string fileContent((std::istreambuf_iterator<char>(file)),
                               std::istreambuf_iterator<char>());
        setContent(fileContent);
        return true;
    }
    
    bool saveToFile(const std::string& filename) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            return false;
        }
        
        file << content;
        return true;
    }
    
    
    void setMaxHistorySize(size_t size);
    size_t getMaxHistorySize() const;
    size_t getUndoCount() const;
    size_t getRedoCount() const;
    void clearHistory();
    
    
    std::vector<std::string> getAutocompleteSuggestions(const std::string& prefix) const;
    void learnWord(const std::string& word);
    
private:
    std::string clipboard;
    std::vector<std::string> dictionary;
    
    void addToUndoHistory(HistoryEntry::Type type, size_t position, 
                         const std::string& text, size_t length);
    void trimHistoryIfNeeded();
    void loadDefaultDictionary();
    bool isWordInDictionary(const std::string& word) const;
};

#endif // DOCUMENT_H