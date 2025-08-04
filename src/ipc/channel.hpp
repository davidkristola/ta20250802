#pragma once

#include "commands.hpp"

#include <deque>
#include <mutex>

namespace ta {

class Channel {
    mutable std::mutex m_mutex;
    std::deque<Command> m_queue;
public:
    bool empty() const noexcept;
    void send(Command command) noexcept;
    Command receive() noexcept;
};

} // namespace ta
