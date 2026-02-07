#include "editor.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
#include <iostream>
#include <stdexcept>

Editor::Editor(size_t maxHistory) 
    : maxHistorySize(maxHistory), 
      currentMode(EditorMode::NORMAL),
      dictionaryRoot(std::make_unique<TrieNode>()) { // ساخت ریشه Trie خالی
    
    document = std::make_unique<Document>(maxHistory); // ایجاد Document
    loadDefaultDictionary(); // کلمات دیفالت دیکشنری لود میشود
}


bool Editor::insertText(size_t position, const std::string& text) {
    if (!isValidPosition(position) && position != getTextLength()) {
        return false;
    }
    
    bool success = document->insert(position, text);
    
    if (success && !text.empty()) {
        std::string currentWord;
        for (char c : text) {
            if (std::isalpha(c)) {
                currentWord += c;
            } else if (!currentWord.empty()) {
                addWordToDictionary(currentWord);
                currentWord.clear();
            }
        }
        if (!currentWord.empty()) {
            addWordToDictionary(currentWord);
        }
    }
    
    return success;
}

bool Editor::deleteText(size_t position, size_t length) {
    if (!isValidRange(position, length)) {
        return false;
    }
    
    return document->remove(position, length); // دستور حذف را به شیء document بده و نتیجه‌اش را بازگردان
}

bool Editor::copyText(size_t position, size_t length) {
    if (!isValidRange(position, length)) {
        return false;
    }
    
    clipboard = document->copy(position, length);
    document->copyToClipboard(position, length);
    return true;
}

bool Editor::pasteText(size_t position) {
    if (clipboard.empty()) {
        return false;
    }
    
    if (!isValidPosition(position) && position != getTextLength()) {
        return false;
    }
    
    return document->pasteFromClipboard(position);
}

bool Editor::cutText(size_t position, size_t length) {
    if (copyText(position, length)) {
        return deleteText(position, length);
    }
    return false;
}

// --- undo/redo

bool Editor::undo() {
    return document->undo();
}

bool Editor::redo() {
    return document->redo();
}

bool Editor::canUndo() const {
    return document->canUndo();
}

bool Editor::canRedo() const {
    return document->canRedo();
}

// --- نمایش

std::string Editor::getText() const {
    return document->getContent();
}

void Editor::printText() const {
    document->print();
}

void Editor::printWithLineNumbers() const {
    std::string content = document->getContent();
    std::istringstream stream(content);
    std::string line;
    size_t lineNumber = 1;
    
    std::cout << "=== Text with Line Numbers ===" << std::endl;
    while (std::getline(stream, line)) {
        std::cout << lineNumber << ":\t" << line << std::endl;
        lineNumber++;
    }
    if (content.empty() || content.back() == '\n') {
        std::cout << lineNumber << ":\t" << std::endl;
    }
}

// --- وضعیت

size_t Editor::getTextLength() const {
    return document->getLength();
}

bool Editor::isClipboardEmpty() const {
    return clipboard.empty();
}

// 🆕 اضافه کردن این تابع
std::string Editor::getClipboardContent() const {
    return clipboard;
}

// --- مدیریت فایل ---

bool Editor::loadFromFile(const std::string& filename) {
    bool success = document->loadFromFile(filename);
    if (success) {
        std::string content = document->getContent();
        std::string currentWord;
        
        for (char c : content) {
            if (std::isalpha(c)) {
                currentWord += c;
            } else if (!currentWord.empty()) {
                addWordToDictionary(currentWord);
                currentWord.clear();
            }
        }
        if (!currentWord.empty()) {
            addWordToDictionary(currentWord);
        }
    }
    return success;
}

bool Editor::saveToFile(const std::string& filename) {
    return document->saveToFile(filename);
}

// --- اعتبارسنجی

bool Editor::isValidPosition(size_t position) const {
    return document->isValidPosition(position);
}

bool Editor::isValidRange(size_t position, size_t length) const {
    return document->isValidRange(position, length);
}

// --- 

void Editor::setMaxHistorySize(size_t size) {
    maxHistorySize = size;
    document->setMaxHistorySize(size);
}

size_t Editor::getMaxHistorySize() const {
    return maxHistorySize;
}

size_t Editor::getUndoCount() const {
    return document->getUndoCount();
}

size_t Editor::getRedoCount() const {
    return document->getRedoCount();
}

void Editor::clearHistory() {
    document->clearHistory();
}



std::vector<std::string> Editor::getAutocompleteSuggestions(const std::string& prefix) {
    std::vector<std::string> suggestions;
    
    if (prefix.empty() || dictionaryRoot == nullptr) {
        return suggestions;
    }
    
    TrieNode* current = dictionaryRoot.get();
    
    for (char c : prefix) {
        char lowerC = std::tolower(c);
        if (current->children.find(lowerC) == current->children.end()) {
            return suggestions;
        }
        current = current->children[lowerC].get();
    }
    
    std::string currentWord = prefix;
    findAllWordsWithPrefix(current, prefix, currentWord, suggestions);
    
    auto docSuggestions = document->getAutocompleteSuggestions(prefix);
    suggestions.insert(suggestions.end(), docSuggestions.begin(), docSuggestions.end());
    
    std::sort(suggestions.begin(), suggestions.end());
    suggestions.erase(std::unique(suggestions.begin(), suggestions.end()), suggestions.end());
    
    const size_t MAX_SUGGESTIONS = 5;
    if (suggestions.size() > MAX_SUGGESTIONS) {
        suggestions.resize(MAX_SUGGESTIONS);
    }
    
    return suggestions;
}

void Editor::addWordToDictionary(const std::string& word) {
    if (word.empty()) {
        return;
    }
    
    bool isValidWord = true;
    for (char c : word) {
        if (!std::isalpha(c)) {
            isValidWord = false;
            break;
        }
    }
    
    if (isValidWord) {
        insertWordToTrie(word);
        document->learnWord(word);
    }
}

void Editor::loadDictionaryFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open dictionary file: " + filename);
    }
    
    std::string word;
    while (file >> word) {
        word.erase(std::remove_if(word.begin(), word.end(), 
                                 [](char c) { return std::ispunct(c); }), 
                  word.end());
        
        if (!word.empty()) {
            addWordToDictionary(word);
        }
    }
    
    file.close();
}

void Editor::saveDictionaryToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot create dictionary file: " + filename);
    }
    
    std::vector<std::string> allWords;
    std::string current;
    collectWordsFromTrie(dictionaryRoot.get(), current, allWords);
    
    std::sort(allWords.begin(), allWords.end());
    for (const auto& word : allWords) {
        file << word << std::endl;
    }
    
    file.close();
}

size_t Editor::getDictionarySize() const {
    std::vector<std::string> allWords;
    std::string current;
    Editor* nonConstThis = const_cast<Editor*>(this);
    nonConstThis->collectWordsFromTrie(dictionaryRoot.get(), current, allWords);
    return allWords.size();
}


std::vector<size_t> Editor::searchText(const std::string& pattern, bool caseSensitive) const {
    std::vector<size_t> positions;
    
    if (pattern.empty()) {
        return positions;
    }
    
    std::string text = document->getContent();
    std::string searchPattern = pattern;
    std::string searchText = text;
    
    if (!caseSensitive) {
        std::transform(searchPattern.begin(), searchPattern.end(), searchPattern.begin(),
                      [](unsigned char c) { return std::tolower(c); });
        std::transform(searchText.begin(), searchText.end(), searchText.begin(),
                      [](unsigned char c) { return std::tolower(c); });
    }
    
    size_t pos = 0;
    while ((pos = searchText.find(searchPattern, pos)) != std::string::npos) {
        positions.push_back(pos);
        pos += searchPattern.length();
    }
    
    return positions;
}

bool Editor::replaceText(const std::string& oldText, const std::string& newText, bool replaceAll) {
    if (oldText.empty()) {
        return false;
    }
    
    std::vector<size_t> positions = searchText(oldText, true);
    if (positions.empty()) {
        return false;
    }
    
    if (replaceAll) {
        for (auto it = positions.rbegin(); it != positions.rend(); ++it) {
            if (!document->remove(*it, oldText.length())) {
                return false;
            }
            if (!document->insert(*it, newText)) {
                return false;
            }
        }
        return true;
    } else {
        size_t firstPos = positions[0];
        if (document->remove(firstPos, oldText.length())) {
            return document->insert(firstPos, newText);
        }
        return false;
    }
}

// --- ابزارهای کمکی ---

void Editor::clear() {
    document->clear();
    clipboard.clear();
}

void Editor::setText(const std::string& text) {
    document->setContent(text);
}

std::string Editor::getWordAtPosition(size_t position) const {
    return extractWordAtPosition(position);
}

std::string Editor::getLine(size_t lineNumber) const {
    std::string content = document->getContent();
    std::istringstream stream(content);
    std::string line;
    
    for (size_t i = 0; i <= lineNumber; i++) {
        if (!std::getline(stream, line)) {
            return "";
        }
    }
    
    return line;
}

size_t Editor::getLineCount() const {
    std::string content = document->getContent();
    if (content.empty()) {
        return 1;
    }
    
    size_t count = std::count(content.begin(), content.end(), '\n');
    if (!content.empty() && content.back() != '\n') {
        count++;
    }
    
    return count;
}

// --- متدهای خصوصی برای Autocomplete ---

void Editor::insertWordToTrie(const std::string& word) {
    TrieNode* current = dictionaryRoot.get();
    
    for (char c : word) {
        char lowerC = std::tolower(c);
        if (current->children.find(lowerC) == current->children.end()) {
            current->children[lowerC] = std::make_unique<TrieNode>();
        }
        current = current->children[lowerC].get();
    }
    
    current->isEndOfWord = true;
}

bool Editor::searchWordInTrie(const std::string& word) const {
    TrieNode* current = dictionaryRoot.get();
    
    for (char c : word) {
        char lowerC = std::tolower(c);
        if (current->children.find(lowerC) == current->children.end()) {
            return false;
        }
        current = current->children[lowerC].get();
    }
    
    return current->isEndOfWord;
}

void Editor::collectWordsFromTrie(TrieNode* node, std::string& current, 
                                 std::vector<std::string>& results) {
    if (node == nullptr) {
        return;
    }
    
    if (node->isEndOfWord) {
        results.push_back(current);
    }
    
    for (const auto& pair : node->children) {
        current.push_back(pair.first);
        collectWordsFromTrie(pair.second.get(), current, results);
        current.pop_back();
    }
}

void Editor::findAllWordsWithPrefix(TrieNode* node, const std::string& prefix, 
                                   std::string& current, std::vector<std::string>& results) {
    if (node == nullptr) {
        return;
    }
    
    if (node->isEndOfWord && current.length() > prefix.length()) {
        results.push_back(current);
    }
    
    for (const auto& pair : node->children) {
        current.push_back(pair.first);
        findAllWordsWithPrefix(pair.second.get(), prefix, current, results);
        current.pop_back();
    }
}

void Editor::loadDefaultDictionary() {
    std::vector<std::string> defaultWords = {
        "hello", "world", "program", "computer", "university",
        "project", "editor", "text", "data", "structure",
        "insert", "delete", "copy", "paste", "undo", "redo",
        "file", "open", "save", "edit", "search", "replace",
        "help", "helicopter", "helium", "helmet", "helpless"
    };
    
    for (const auto& word : defaultWords) {
        addWordToDictionary(word);
    }
}

std::string Editor::extractWordAtPosition(size_t position) const {
    std::string text = document->getContent();
    
    if (position >= text.length()) {
        return "";
    }
    
    size_t start = position;
    while (start > 0 && std::isalpha(text[start - 1])) {
        start--;
    }
    
    size_t end = position;
    while (end < text.length() && std::isalpha(text[end])) {
        end++;
    }
    
    if (start < end) {
        return text.substr(start, end - start);
    }
    
    return "";
}

void Editor::trimHistoryIfNeeded() {
    // در Document پیاده‌سازی شده
}