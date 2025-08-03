#include "motor.hpp"

#include <cmath>

namespace ta {

constexpr float PER_SECOND_FACTOR = 250.0f;

bool Motor::is_enabled() const noexcept {
    return m_enabled;
}

short Motor::rpm() const noexcept {
    return m_rpm;
}

float Motor::state_of_charge() const noexcept {
    return m_charge;
}

void Motor::enable() noexcept {
    m_enabled = true;
}
void Motor::disable() noexcept {
    m_enabled = false;
}
void Motor::set_speed(short rpm) noexcept {
    if (m_enabled) {
        m_rpm = rpm;
    } else {
        ++m_error_count;
    }
}

void Motor::step(bool update_soc) noexcept {
    m_accumulated_use += static_cast<float>(abs(m_rpm));
    m_use_increments += 1.0f;
    if (update_soc) {
        const float average_usage = m_accumulated_use / m_use_increments;
        const float charge_decrease = average_usage / PER_SECOND_FACTOR;
        m_charge -= charge_decrease;
        if (m_charge < 0.0f) {
            m_charge = 0.0f; // nothing left in the battery
            m_rpm = 0;
            m_enabled = false;
        }
        m_accumulated_use = 0.0f;
        m_use_increments = 0.0f;
    }
}

} // namespace ta
