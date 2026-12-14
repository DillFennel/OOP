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
    // Динамический полиморфизм, метод выбирается по vtable прямо во время выполнения
    virtual std::string GetText() const { return text; }
};

class ErrorMessage : public Message {
    int code;
public:
    ErrorMessage(int id_, int code_, const std::string& text_) : Message(id_, text_), code(code_) {}
    // Динамический полиморфизм, метод выбирается по vtable прямо во время выполнения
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
    // Статический полиморфизм, конструктор выбирается на этапе компиляции
    WarningMessage(int id, const std::string& text, WarningLevel level_) : Message(id, text), level(level_) {}
    WarningMessage(int id, const std::string& text) : Message(id, text), level(WarningLevel::LOW) {}
    // Динамический полиморфизм, метод выбирается по vtable прямо во время выполнения
    std::string GetText() const override {
        return "WARN (" + names[level] + "): " + Message::GetText();
    }
};

void PrintMessage(const Message& message) {
    // Динамический полиморфизм, метод выбирается по vtable прямо во время выполнения
    std::cout << message.GetText() << std::endl;
}

int main () {
    Message message(1, "Hello, world!");
    ErrorMessage error(2, 404, "File not found");
    // Статический полиморфизм, тут выбирается нужный конструктор
    WarningMessage warning(3, "Low disk space", HIGH);
    WarningMessage warning2(4, "Low memory");
    PrintMessage(message);
    PrintMessage(error);
    PrintMessage(warning);
    PrintMessage(warning2);
}