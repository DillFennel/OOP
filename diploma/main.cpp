#include <iostream>
#include <queue>
#include <string>
#include <memory>

#include "message.h"
#include "producer.h"
#include "consumer.h"

#include "simpleChannel.h"
#include "newChannel.h"

void PrintMessage(const Message& message) {
    std::cout << message.GetText() << '\n';
}

int main(int argc, char** argv) {
    Message message(1, "Обычное сообщение");
    ErrorMessage error(2, 404, "Файл не найден");
    WarningMessage warning(3, "Мало свободного места", LOW);

    std::cout << "Полиморфизм сообщений\n";
    PrintMessage(message);
    PrintMessage(error);
    PrintMessage(warning);

    std::cout << "\nРабота канала\n";
    const bool use_new_channel = (argc > 1 && std::string(argv[1]) == "--new_channel");

    std::unique_ptr<Channel> channel;
    if (use_new_channel) {
        channel = std::make_unique<NewChannel>();
    } else {
        channel = std::make_unique<SimpleChannel>();
    }

    Producer producer(*channel);
    Consumer consumer(*channel);

    producer.Publish(Message(1, "Первое сообщение"));
    producer.Publish(Message(2, "Второе сообщение"));

    int counter = 0;
    while (consumer.ProcessNext()) {
        counter++;
        std::cout << "Обработано сообщений: " << counter << std::endl;
        std::cout << "Осталось сообщений: " << channel->get_size() << std::endl;
    }
    std::cout << "Всего опубликовано: " << channel->get_published_count() << std::endl;
    std::cout << "Все сообщения обработаны.\n";
    return 0;
}
