#pragma once

#include "message.h"

class ReceiveChannel {
public:
    virtual ~ReceiveChannel() = default;
    virtual bool try_receive(Message& out) = 0;
    virtual void commit(const Message& message) = 0;
};
