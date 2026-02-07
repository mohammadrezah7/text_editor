#include "action.h"
#include <sstream>
#include <chrono>

TextAction TextAction::makeInsert(size_t pos, const std::string& txt) {
    TextAction action;
    action.type = ActionType::INSERT;
    action.position = pos;
    action.text = txt;
    action.length = txt.length();
    action.clipboardContent = "";
    action.replacement = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    action.metadata.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return action;
}

TextAction TextAction::makeDelete(size_t pos, const std::string& txt, size_t len) {
    TextAction action;
    action.type = ActionType::DELETE;
    action.position = pos;
    action.text = txt;
    action.length = len;
    action.clipboardContent = "";
    action.replacement = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    action.metadata.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return action;
}

TextAction TextAction::makeCopy(size_t pos, size_t len, const std::string& copied) {
    TextAction action;
    action.type = ActionType::COPY;
    action.position = pos;
    action.text = "";
    action.length = len;
    action.clipboardContent = copied;
    action.replacement = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    action.metadata.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return action;
}

TextAction TextAction::makePaste(size_t pos, const std::string& clipboard) {
    TextAction action;
    action.type = ActionType::PASTE;
    action.position = pos;
    action.text = "";
    action.length = clipboard.length();
    action.clipboardContent = clipboard;
    action.replacement = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    action.metadata.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return action;
}

TextAction TextAction::makeCut(size_t pos, size_t len, const std::string& cutText) {
    TextAction action;
    action.type = ActionType::CUT;
    action.position = pos;
    action.text = cutText;
    action.length = len;
    action.clipboardContent = cutText;
    action.replacement = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    action.metadata.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return action;
}

TextAction TextAction::makeUndo() {
    TextAction action;
    action.type = ActionType::UNDO;
    action.position = 0;
    action.text = "";
    action.length = 0;
    action.clipboardContent = "";
    action.replacement = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    action.metadata.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return action;
}

TextAction TextAction::makeRedo() {
    TextAction action;
    action.type = ActionType::REDO;
    action.position = 0;
    action.text = "";
    action.length = 0;
    action.clipboardContent = "";
    action.replacement = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    action.metadata.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
    return action;
}



TextAction TextAction::makeReplace(size_t pos, size_t len, 
                                  const std::string& oldText, const std::string& newText) {
    TextAction action;
    action.type = ActionType::REPLACE;
    action.position = pos;
    action.text = oldText;
    action.length = len;
    action.replacement = newText;
    action.clipboardContent = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    return action;
}

TextAction TextAction::makeReplaceAll(const std::vector<size_t>& positions, 
                                     const std::string& oldText, const std::string& newText) {
    TextAction action;
    action.type = ActionType::REPLACE_ALL;
    action.position = 0;
    action.text = oldText;
    action.length = oldText.length();
    action.replacement = newText;
    action.positions = positions;
    action.clipboardContent = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    return action;
}

TextAction TextAction::makeFormat(ActionType formatType, size_t pos, size_t len) {
    TextAction action;
    action.type = formatType;
    action.position = pos;
    action.text = "";
    action.length = len;
    action.replacement = "";
    action.clipboardContent = "";
    action.filename = "";
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    return action;
}

TextAction TextAction::makeFileOperation(ActionType fileOp, const std::string& fname) {
    TextAction action;
    action.type = fileOp;
    action.position = 0;
    action.text = "";
    action.length = 0;
    action.replacement = "";
    action.clipboardContent = "";
    action.filename = fname;
    action.metadata.wasSuccessful = true;
    action.metadata.errorMessage = "";
    return action;
}

TextAction TextAction::makeFind(const std::string& query, const std::vector<size_t>& foundPositions) {
    TextAction action;
    action.type = ActionType::FIND_ALL;
    action.position = 0;
    action.text = query;
    action.length = query.length();
    action.replacement = "";
    action.clipboardContent = "";
    action.filename = "";
    action.positions = foundPositions;
    action.metadata.wasSuccessful = !foundPositions.empty();
    action.metadata.errorMessage = foundPositions.empty() ? "Pattern not found" : "";
    return action;
}



std::string TextAction::getTypeName() const {
    switch (type) {
        case ActionType::INSERT: return "INSERT";
        case ActionType::DELETE: return "DELETE";
        case ActionType::COPY: return "COPY";
        case ActionType::PASTE: return "PASTE";
        case ActionType::CUT: return "CUT";
        case ActionType::UNDO: return "UNDO";
        case ActionType::REDO: return "REDO";
        case ActionType::REPLACE: return "REPLACE";
        case ActionType::REPLACE_ALL: return "REPLACE_ALL";
        case ActionType::FORMAT_UPPER: return "UPPERCASE";
        case ActionType::FORMAT_LOWER: return "LOWERCASE";
        case ActionType::FORMAT_TITLE: return "TITLECASE";
        case ActionType::AUTOCOMPLETE: return "AUTOCOMPLETE";
        case ActionType::CLEAR_FORMATTING: return "CLEAR_FORMAT";
        case ActionType::FILE_LOAD: return "LOAD_FILE";
        case ActionType::FILE_SAVE: return "SAVE_FILE";
        case ActionType::FIND: return "FIND";
        case ActionType::FIND_ALL: return "FIND_ALL";
        default: return "UNKNOWN";
    }
}

bool TextAction::isUndoable() const {
    switch (type) {
        case ActionType::INSERT:
        case ActionType::DELETE:
        case ActionType::PASTE:
        case ActionType::CUT:
        case ActionType::REPLACE:
        case ActionType::REPLACE_ALL:
        case ActionType::FORMAT_UPPER:
        case ActionType::FORMAT_LOWER:
        case ActionType::FORMAT_TITLE:
        case ActionType::AUTOCOMPLETE:
        case ActionType::CLEAR_FORMATTING:
            return true;
            
        case ActionType::COPY:
        case ActionType::FILE_LOAD:
        case ActionType::FILE_SAVE:
        case ActionType::FIND:
        case ActionType::FIND_ALL:
        case ActionType::UNDO:      // UNDO خودش undoable نیست
        case ActionType::REDO:      // REDO هم undoable نیست
            return false;
            
        default:
            return false;
    }
}

bool TextAction::isFileOperation() const {
    return type == ActionType::FILE_LOAD || type == ActionType::FILE_SAVE;
}

bool TextAction::isFormatOperation() const {
    return type == ActionType::FORMAT_UPPER || 
           type == ActionType::FORMAT_LOWER || 
           type == ActionType::FORMAT_TITLE ||
           type == ActionType::CLEAR_FORMATTING;
}