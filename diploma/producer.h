#pragma once

#include "sendChannel.h"

class Producer {
    SendChannel& channel;
public:
    explicit Producer(SendChannel& channel_) : channel(channel_) {}

    void Publish(const Message& message) {
        channel.publish(message);
    }
};
