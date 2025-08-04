#include "formatter.hpp"

#include <cstdio>

namespace ta {

Formatter::Formatter(float delta_time, bool motor_on, short rpm, float state_of_charge) noexcept
    : m_delta_time(delta_time), m_on(motor_on), m_rpm(rpm), m_soc(state_of_charge)
{
}

std::string Formatter::get() const noexcept {
    char answer[64] = {0};
    const auto status = std::snprintf(answer, sizeof(answer), "%.2f SEC, MOTOR %s, %5d RPM, %3.0f%% SOC", m_delta_time, (m_on ? " ON" : "OFF"), m_rpm, m_soc);
    return std::string(answer);
}

} // namespace ta
