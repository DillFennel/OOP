#pragma once

#include <iostream>
#include "receiveChannel.h"

class Consumer {
    ReceiveChannel& channel;
public:
    explicit Consumer(ReceiveChannel& channel_) : channel(channel_) {}

    bool ProcessNext() {
        Message message(0, "");
        if (!channel.try_receive(message)) return false;

        std::cout << "Размер очереди до Commit(): " << channel.get_size() << '\n';
        std::cout << "Consumer: обработка сообщения " << message.GetId()
                  << ": " << message.GetText() << std::endl;

        channel.commit(message);
        return true;
    }
};
