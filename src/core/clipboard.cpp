#include "clipboard.h"
#include <algorithm>
#include <sstream>
#include <stdexcept>
#include <cctype>

Clipboard::Clipboard(ClipboardMode initialMode) 
    : mode(initialMode), slots(MAX_SLOTS) {
    // Initialize slots with empty strings
    for (auto& slot : slots) {
        slot = "";
    }
}

// --- عملیات اصلی (اجباری) ---

void Clipboard::copy(const std::string& text) {
    primaryContent = text;
    
    
    if (mode == ClipboardMode::HISTORY || mode == ClipboardMode::MULTIPLE) {
        addToHistory(text);
    }
    
    
    if (mode == ClipboardMode::MULTIPLE) {
        copyToSlot(0, text);
    }
}

void Clipboard::cut(const std::string& text) {
    copy(text); // Cut هم مثل copy عمل می‌کند
}

std::string Clipboard::paste() const {
    return primaryContent;
}

bool Clipboard::isEmpty() const {
    return primaryContent.empty();
}

void Clipboard::clear() {
    primaryContent.clear();
    
    
    if (mode == ClipboardMode::MULTIPLE) {
        for (auto& slot : slots) {
            slot.clear();
        }
    }
}

std::string Clipboard::getContent() const {
    return primaryContent;
}


void Clipboard::copyToSlot(size_t slot, const std::string& text) {
    if (!isValidSlot(slot)) {
        throw std::out_of_range("Invalid clipboard slot");
    }
    
    ensureSlotCapacity(slot + 1);
    slots[slot] = text;
    
    // اگر اسلات 0 کپی شود، محتوای اصلی هم آپدیت می‌شود
    if (slot == 0) {
        primaryContent = text;
    }
}

std::string Clipboard::pasteFromSlot(size_t slot) const {
    if (!isValidSlot(slot)) {
        throw std::out_of_range("Invalid clipboard slot");
    }
    
    return slots[slot];
}

bool Clipboard::isSlotEmpty(size_t slot) const {
    return !isValidSlot(slot) || slots[slot].empty();
}

void Clipboard::clearSlot(size_t slot) {
    if (isValidSlot(slot)) {
        slots[slot].clear();
        
        // اگر اسلات 0 پاک شود، محتوای اصلی هم پاک می‌شود
        if (slot == 0) {
            primaryContent.clear();
        }
    }
}

size_t Clipboard::getSlotCount() const {
    return slots.size();
}


void Clipboard::addToHistory(const std::string& text) {
    // اگر متن تکراری است، قبلی را حذف کن
    auto it = std::find(history.begin(), history.end(), text);
    if (it != history.end()) {
        history.erase(it);
    }
    
    history.push_front(text); // جدیدترین ابتدا
    trimHistory();
}

std::string Clipboard::getFromHistory(size_t index) const {
    if (!isValidHistoryIndex(index)) {
        throw std::out_of_range("Invalid history index");
    }
    
    return history[index];
}

std::vector<std::string> Clipboard::getHistory(size_t maxItems) const {
    std::vector<std::string> result;
    size_t count = std::min(maxItems, history.size());
    
    for (size_t i = 0; i < count; i++) {
        result.push_back(history[i]);
    }
    
    return result;
}

void Clipboard::clearHistory() {
    history.clear();
}

size_t Clipboard::getHistorySize() const {
    return history.size();
}


void Clipboard::setMode(ClipboardMode newMode) {
    mode = newMode;
    
    // تغییر حالت ممکن است نیاز به پاک‌سازی داشته باشد
    if (newMode == ClipboardMode::SINGLE) {
        // فقط محتوای اصلی حفظ شود
        if (!slots.empty()) {
            primaryContent = slots[0];
        }
        slots.clear();
        history.clear();
    } else if (newMode == ClipboardMode::MULTIPLE) {
        ensureSlotCapacity(MAX_SLOTS);
    }
}

Clipboard::ClipboardMode Clipboard::getMode() const {
    return mode;
}

std::string Clipboard::getModeName() const {
    switch (mode) {
        case ClipboardMode::SINGLE: return "Single Clipboard";
        case ClipboardMode::MULTIPLE: return "Multiple Clipboards";
        case ClipboardMode::HISTORY: return "Clipboard History";
        case ClipboardMode::SHARED: return "Shared Clipboard";
        default: return "Unknown";
    }
}



bool Clipboard::contains(const std::string& substring) const {
    if (substring.empty()) return false;
    
    // جستجو در محتوای اصلی
    if (primaryContent.find(substring) != std::string::npos) {
        return true;
    }
    
    // جستجو در اسلات‌ها (در حالت MULTIPLE)
    if (mode == ClipboardMode::MULTIPLE) {
        for (const auto& slot : slots) {
            if (slot.find(substring) != std::string::npos) {
                return true;
            }
        }
    }
    
    return false;
}

std::vector<size_t> Clipboard::searchInHistory(const std::string& query) const {
    std::vector<size_t> results;
    
    if (query.empty()) {
        return results;
    }
    
    std::string lowerQuery = query;
    std::transform(lowerQuery.begin(), lowerQuery.end(), lowerQuery.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    
    for (size_t i = 0; i < history.size(); i++) {
        std::string lowerItem = history[i];
        std::transform(lowerItem.begin(), lowerItem.end(), lowerItem.begin(),
                      [](unsigned char c){ return std::tolower(c); });
        
        if (lowerItem.find(lowerQuery) != std::string::npos) {
            results.push_back(i);
        }
    }
    
    return results;
}


std::string Clipboard::mergeSlots(const std::vector<size_t>& slotsToMerge, 
                                 const std::string& separator) const {
    std::stringstream merged;
    
    for (size_t i = 0; i < slotsToMerge.size(); i++) {
        size_t slot = slotsToMerge[i];
        
        if (isValidSlot(slot) && !slots[slot].empty()) {
            if (i > 0) {
                merged << separator;
            }
            merged << slots[slot];
        }
    }
    
    return merged.str();
}


std::string Clipboard::toJSON() const {
    std::stringstream json;
    json << "{";
    json << "\"mode\":\"" << getModeName() << "\",";
    json << "\"primary\":\"" << primaryContent << "\",";
    
    if (mode == ClipboardMode::MULTIPLE) {
        json << "\"slots\":[";
        for (size_t i = 0; i < slots.size(); i++) {
            if (i > 0) json << ",";
            json << "\"" << slots[i] << "\"";
        }
        json << "],";
    }
    
    if (!history.empty()) {
        json << "\"history\":[";
        for (size_t i = 0; i < history.size(); i++) {
            if (i > 0) json << ",";
            json << "\"" << history[i] << "\"";
        }
        json << "]";
    }
    
    json << "}";
    return json.str();
}

// --- متدهای خصوصی ---

bool Clipboard::isValidSlot(size_t slot) const {
    return slot < slots.size();
}

bool Clipboard::isValidHistoryIndex(size_t index) const {
    return index < history.size();
}

void Clipboard::trimHistory() {
    while (history.size() > MAX_HISTORY) {
        history.pop_back();
    }
}

void Clipboard::ensureSlotCapacity(size_t requiredSlots) {
    if (slots.size() < requiredSlots) {
        slots.resize(requiredSlots, "");
    }
}