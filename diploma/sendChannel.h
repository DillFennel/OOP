#pragma once

#include "message.h"

class SendChannel {
public:
    virtual ~SendChannel() = default;
    virtual void publish(const Message& message) = 0;
};
