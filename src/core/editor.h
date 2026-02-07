#ifndef EDITOR_H
#define EDITOR_H

#include "document.h"
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

enum class EditorMode {
    NORMAL,
    INSERT,
    VISUAL
};

class Editor {
private:
    std::unique_ptr<Document> document;
    size_t maxHistorySize;
    
    // برای Autocomplete
    struct TrieNode {
        std::unordered_map<char, std::unique_ptr<TrieNode>> children;
        bool isEndOfWord;
        
        TrieNode() : isEndOfWord(false) {}
    };
    std::unique_ptr<TrieNode> dictionaryRoot;
    
    EditorMode currentMode;  //
    std::string clipboard;
    
public:
    Editor(size_t maxHistory = 100);
    ~Editor();
    
    // --- عملیات اصلی ---
    bool insertText(size_t position, const std::string& text);
    bool deleteText(size_t position, size_t length);
    bool copyText(size_t position, size_t length);
    bool pasteText(size_t position);
    bool cutText(size_t position, size_t length);
    
    // --- undo/redo ---
    bool undo();
    bool redo();
    bool canUndo() const;
    bool canRedo() const;
    
    // --- نمایش ---
    std::string getText() const;
    void printText() const;
    void printWithLineNumbers() const;
    
    // --- وضعیت ---
    size_t getTextLength() const;
    bool isClipboardEmpty() const;
    std::string getClipboardContent() const;  // 
    
    // --- مدیریت فایل ---
    bool loadFromFile(const std::string& filename);
    bool saveToFile(const std::string& filename);
    
    // --- اعتبارسنجی ---
    bool isValidPosition(size_t position) const;
    bool isValidRange(size_t position, size_t length) const;
    
    
    void setMaxHistorySize(size_t size);
    size_t getMaxHistorySize() const;
    size_t getUndoCount() const;
    size_t getRedoCount() const;
    void clearHistory();
    
    // ---  Autocomplete هوشمند ---
    std::vector<std::string> getAutocompleteSuggestions(const std::string& prefix);
    void addWordToDictionary(const std::string& word);
    void loadDictionaryFromFile(const std::string& filename);
    void saveDictionaryToFile(const std::string& filename);
    size_t getDictionarySize() const;
    
    // --- اجستجوی پیشرفته ---
    std::vector<size_t> searchText(const std::string& pattern, bool caseSensitive = true) const;
    bool replaceText(const std::string& oldText, const std::string& newText, bool replaceAll = false);
    
    // --- ابزارهای کمکی ---
    void clear();
    void setText(const std::string& text);
    std::string getWordAtPosition(size_t position) const;
    std::string getLine(size_t lineNumber) const;
    size_t getLineCount() const;
    
private:
    // متدهای خصوصی برای Autocomplete
    void insertWordToTrie(const std::string& word);
    bool searchWordInTrie(const std::string& word) const;
    void collectWordsFromTrie(TrieNode* node, std::string& current, 
                             std::vector<std::string>& results);
    void findAllWordsWithPrefix(TrieNode* node, const std::string& prefix, 
                               std::string& current, std::vector<std::string>& results);
    
    void loadDefaultDictionary();
    std::string extractWordAtPosition(size_t position) const;
    void trimHistoryIfNeeded();
};

#endif // EDITOR_H