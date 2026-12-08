#include <string>
#include <iostream>
#include <vector>

class Message {
    int id;
    std::string text;
public:
    Message(int id_, const std::string& text_) : id(id_), text(text_) {}
    virtual ~Message() = default;

    int GetId() const { return id; }
    virtual std::string GetText() const { return text; }
};

class ErrorMessage : public Message {
    int code;
public:
    ErrorMessage(int id_, int code_, const std::string& text_) : Message(id_, text_), code(code_) {}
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
    std::string GetText() const override {
        return "WARN (" + names[level] + "): " + Message::GetText();
    }
};

void PrintMessage(const Message& message) {
    std::cout << message.GetText() << std::endl;
}

int main () {
    Message message(1, "Hello, world!");
    ErrorMessage error(2, 404, "File not found");
    WarningMessage warning(3, "Low disk space", LOW);
    PrintMessage(message);
    PrintMessage(error);
    PrintMessage(warning);
}