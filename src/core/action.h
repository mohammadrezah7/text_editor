#ifndef ACTION_H
#define ACTION_H

#include <string>
#include <vector>
#include <chrono> // کتابخانه مختص زمان و تایم

enum class ActionType { // عملیات های اصلی رو توی قالب ای نام کلاس نگه میداریم
    INSERT,
    DELETE,
    COPY,
    PASTE,
    CUT,
    UNDO,          
    REDO,           
    REPLACE,
    REPLACE_ALL,
    FORMAT_UPPER,
    FORMAT_LOWER,
    FORMAT_TITLE,
    AUTOCOMPLETE,
    CLEAR_FORMATTING,
    FILE_LOAD,
    FILE_SAVE,
    FIND,
    FIND_ALL
};

struct TextAction { // میایم و اطلاعات یک ویرایشی که انجام میدیم رو اینجا مشخص میکنیم
    ActionType type;
    size_t position;
    size_t length;
    std::string text;
    std::string replacement;
    std::string clipboardContent;
    std::string filename;
    std::vector<size_t> positions;
    
    struct {
        bool wasSuccessful;
        std::string errorMessage;
        size_t timestamp; // زملن ثبت ویرایش
    } metadata; // برای برگرداندن اطلاعات اضافی
    // یک متغیری که جنسش همون استراکته
    // سازنده‌های اصلی
    // اینجا میایم و اشیا رو میسازیم
    static TextAction makeInsert(size_t pos, const std::string& txt);
    static TextAction makeDelete(size_t pos, const std::string& txt, size_t len);
    static TextAction makeCopy(size_t pos, size_t len, const std::string& copied);
    static TextAction makePaste(size_t pos, const std::string& clipboard);
    static TextAction makeCut(size_t pos, size_t len, const std::string& cutText);
    static TextAction makeUndo();
    static TextAction makeRedo();
    
    
    static TextAction makeReplace(size_t pos, size_t len, 
                                 const std::string& oldText, const std::string& newText);
    static TextAction makeReplaceAll(const std::vector<size_t>& positions, 
                                    const std::string& oldText, const std::string& newText);
    static TextAction makeFormat(ActionType formatType, size_t pos, size_t len);
    static TextAction makeFileOperation(ActionType fileOp, const std::string& fname);
    static TextAction makeFind(const std::string& query, const std::vector<size_t>& foundPositions);
    
    // متدهای کمکی
    std::string getTypeName() const;
    bool isUndoable() const;
    bool isFileOperation() const;
    bool isFormatOperation() const;
};

#endif // ACTION_H