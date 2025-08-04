#include "controller.hpp"

#include <algorithm>

namespace ta {

Controller::Controller(std::vector<Command>& commands) noexcept : m_commands(std::move(commands)) {
    std::reverse(std::begin(m_commands), std::end(m_commands));
}

size_t Controller::remaining_commands() const noexcept {
    return m_commands.size();
}

Command Controller::next() noexcept
{
    if (not m_commands.empty()) {
        const auto command = m_commands.back();
        m_commands.pop_back();
        return command;
    }
    return NoCommand{};
}

} // namespace ta
