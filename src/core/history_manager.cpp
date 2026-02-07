#include "history_manager.h"

HistoryManager::HistoryManager(size_t maxSize) 
    : maxHistorySize(maxSize > 0 ? maxSize : 100) {
    // می‌توانستیم مقداری پیش‌فرض برای maxSize در نظر بگیریم
}

void HistoryManager::pushAction(const TextAction& action) {
    // اضافه کردن عمل جدید به undo
    undoDeque.push_back(action);
    
    // پاک کردن redo بعد از عملیات جدید 
    clearRedo();
    
    // اعمال محدودیت تاریخچه 
    applyHistoryLimit();
}

bool HistoryManager::canUndo() const {
    return !undoDeque.empty();
}

bool HistoryManager::canRedo() const {
    return !redoDeque.empty();
}

TextAction HistoryManager::getUndoAction() {
    if (!canUndo()) {
        throw std::runtime_error("Cannot undo: No actions in undo history");
    }
    
    // گرفتن آخرین عمل
    TextAction action = undoDeque.back();
    undoDeque.pop_back();
    
    // اضافه به redo
    redoDeque.push_back(action);
    
    return action;
}

TextAction HistoryManager::getRedoAction() {
    if (!canRedo()) {
        throw std::runtime_error("Cannot redo: No actions in redo history");
    }
    
    // گرفتن آخرین عمل redo
    TextAction action = redoDeque.back();
    redoDeque.pop_back();
    
    // اضافه به undo
    undoDeque.push_back(action);
    
    return action;
}

void HistoryManager::clear() {
    undoDeque.clear();
    redoDeque.clear();
}

void HistoryManager::clearRedo() {
    redoDeque.clear();
}

size_t HistoryManager::getUndoCount() const {
    return undoDeque.size();
}

size_t HistoryManager::getRedoCount() const {
    return redoDeque.size();
}

// ---

void HistoryManager::setMaxHistorySize(size_t maxSize) {
    if (maxSize == 0) {
        throw std::invalid_argument("Max history size must be greater than 0");
    }
    
    maxHistorySize = maxSize;
    applyHistoryLimit(); // اگر تاریخچه فعلی از maxSize جدید بیشتر باشد، قدیمی‌ترین‌ها را حذف می‌کند
}

size_t HistoryManager::getMaxHistorySize() const {
    return maxHistorySize;
}

// --- متدهای خصوصی ---

void HistoryManager::applyHistoryLimit() {
    // اگر تعداد اعمال undo بیشتر از حد مجاز است، قدیمی‌ترین‌ها را حذف کن
    while (undoDeque.size() > maxHistorySize) {
        undoDeque.pop_front(); // حذف قدیمی‌ترین عمل
    }
    
    // همین کار برای redo
    while (redoDeque.size() > maxHistorySize) {
        redoDeque.pop_front();
    }
}

bool HistoryManager::isEmpty() const {
    return undoDeque.empty() && redoDeque.empty();
}