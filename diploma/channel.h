#pragma once

#include <cstddef>
#include "sendChannel.h"
#include "receiveChannel.h"

class Channel : public SendChannel, public ReceiveChannel {
    std::size_t published_count = 0;
protected:
    void count_published() { ++published_count; }
public:
    virtual ~Channel() = default;

    virtual std::size_t get_size() const = 0;

    std::size_t get_published_count() const { return published_count; }
};
