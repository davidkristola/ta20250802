#include "channel.hpp"

namespace ta {

bool Channel::empty() const noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    return m_queue.empty();
}

void Channel::send(Command command) noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    m_queue.push_back(command);
}

Command Channel::receive() noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    if (not m_queue.empty()) {
        const auto answer = m_queue.front();
        m_queue.pop_front();
        return answer;
    }
    return NoCommand{};
}

} // namespace ta
