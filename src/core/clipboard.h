#ifndef CLIPBOARD_H
#define CLIPBOARD_H

#include <string>
#include <vector>
#include <memory>
#include <deque>

class Clipboard {
public:
    
    enum class ClipboardMode {
        SINGLE,         // یک کلیپ‌بورد ساده (پیش‌فرض)
        MULTIPLE,       // چند کلیپ‌بورد
        HISTORY,        // تاریخچه کلیپ‌بورد
        SHARED          // کلیپ‌بورد مشترک (برای Qt بعداً)
    };

private:
    std::string primaryContent;          // کلیپ‌بورد اصلی
    std::vector<std::string> slots;      
    std::deque<std::string> history;     
    ClipboardMode mode;                  // حالت فعلی
    
    // تنظیمات
    static const size_t MAX_HISTORY = 20;    // حداکثر تاریخچه
    static const size_t MAX_SLOTS = 10;      // حداکثر تعداد اسلات‌ها
    
public:
    Clipboard(ClipboardMode initialMode = ClipboardMode::SINGLE);
    
    
    void copy(const std::string& text);
    void cut(const std::string& text);
    std::string paste() const;
    
    
    bool isEmpty() const;
    void clear();
    std::string getContent() const;
    
    
    void copyToSlot(size_t slot, const std::string& text);
    std::string pasteFromSlot(size_t slot) const;
    bool isSlotEmpty(size_t slot) const;
    void clearSlot(size_t slot);
    size_t getSlotCount() const;
    
    
    void addToHistory(const std::string& text);
    std::string getFromHistory(size_t index) const;
    std::vector<std::string> getHistory(size_t maxItems = 5) const;
    void clearHistory();
    size_t getHistorySize() const;
    
    
    void setMode(ClipboardMode newMode);
    ClipboardMode getMode() const;
    std::string getModeName() const;
    
    
    bool contains(const std::string& substring) const;
    std::vector<size_t> searchInHistory(const std::string& query) const;
    
    
    std::string mergeSlots(const std::vector<size_t>& slotsToMerge, 
                          const std::string& separator = "\n") const;
    
    
    std::vector<std::string> getAllContents() const; // برای نمایش در GUI
    std::string toJSON() const; // برای ذخیره/بارگذاری
    
private:
    // اعتبارسنجی
    bool isValidSlot(size_t slot) const;
    bool isValidHistoryIndex(size_t index) const;
    
    // مدیریت حافظه
    void trimHistory();
    void ensureSlotCapacity(size_t requiredSlots);
};

#endif // CLIPBOARD_H