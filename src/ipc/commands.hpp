#pragma once

#include <variant>

namespace ta {

struct EnableCommand {};
struct DisableCommand {};

class SpeedCommand {
    short m_rpm;
public:
    explicit SpeedCommand(short rpm) : m_rpm(rpm) {}
    short rpm() const noexcept { return m_rpm; }
};

struct NoCommand {};

using Command = std::variant<EnableCommand, DisableCommand, SpeedCommand, NoCommand>;

} // namespace ta
