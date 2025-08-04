#pragma once

#include "ipc/commands.hpp"

#include <vector>

namespace ta {

class Controller
{
    std::vector<Command> m_commands;
public:
    Controller(std::vector<Command>& commands) noexcept;
    size_t remaining_commands() const noexcept;
    Command next() noexcept;
};

} // namespace ta
