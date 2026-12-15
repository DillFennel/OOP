#pragma once
#include <string>
#include <vector>

class Message {
public:
    Message(int id, const std::string& text) : id_(id), text_(text) {}
    virtual ~Message() = default;

    int GetId() const { return id_; }
    virtual std::string GetText() const { return text_; }

private:
    int id_;
    std::string text_;
};

class ErrorMessage : public Message {
    int code;
public:
    ErrorMessage(int id, int code_, const std::string& text) : Message(id, text), code(code_) {}
    std::string GetText() const override {
        return "ERR " + std::to_string(code) + ": " + Message::GetText();
    }
};

enum WarningLevel {
    LOW,
    MEDIUM,
    HIGH
};
class WarningMessage : public Message {
    WarningLevel level;
    const std::vector<std::string> names = {"LOW", "MEDIUM", "HIGH"};
public:
    WarningMessage(int id, const std::string& text, WarningLevel level_) : Message(id, text), level(level_) {}
    WarningMessage(int id, const std::string& text) : Message(id, text), level(WarningLevel::LOW) {}
    std::string GetText() const override {
        return "WARN (" + names[level] + "): " + Message::GetText();
    }
};
