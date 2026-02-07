#ifndef HISTORY_MANAGER_H
#define HISTORY_MANAGER_H

#include "action.h"  //
#include <deque>
#include <memory>
#include <stdexcept> // برای هندل اگسپشن ها

class HistoryManager {
private:
    // استفاده از deque به جای stack برای امکان محدودسازی
    std::deque<TextAction> undoDeque;
    std::deque<TextAction> redoDeque;
    size_t maxHistorySize; // ا محدودسازی تاریخچه
    
public:
    HistoryManager(size_t maxSize = 100); // پارامتر برای محدودسازی
    
    // مدیریت عملیات
    void pushAction(const TextAction& action);
    
    // undo/redo
    bool canUndo() const;
    bool canRedo() const;
    TextAction getUndoAction();
    TextAction getRedoAction();
    
    // پاک کردن تاریخچه
    void clear();
    void clearRedo();
    
    // اطلاعات
    size_t getUndoCount() const;
    size_t getRedoCount() const;
    
    //
    void setMaxHistorySize(size_t maxSize);
    size_t getMaxHistorySize() const;
    
    // ابزار کمکی
    bool isEmpty() const;
    
private:
    // اعمال محدودیت تاریخچه
    void applyHistoryLimit();
};

#endif // HISTORY_MANAGER_H