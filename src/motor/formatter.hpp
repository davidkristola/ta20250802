#pragma once

#include <string>

namespace ta {

class Formatter {
    float m_delta_time;
    bool  m_on;
    short m_rpm;
    float m_soc;
public:
    Formatter(float delta_time, bool motor_on, short rpm, float state_of_charge) noexcept;
    std::string get() const noexcept;
};

} // namespace ta
