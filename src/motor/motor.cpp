#include "motor.hpp"
#include "signal.hpp"

#include <cmath>

namespace ta {

constexpr float PER_SECOND_FACTOR = 250.0f;
constexpr short UPPER_SPEED_LIMIT = 2000;
constexpr short LOWER_SPEED_LIMIT = -UPPER_SPEED_LIMIT;

bool Motor::is_enabled() const noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    return m_enabled;
}

short Motor::rpm() const noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    return m_rpm;
}

float Motor::state_of_charge() const noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    return m_charge;
}

void Motor::enable() noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    m_enabled = true;
}

void Motor::disable() noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    m_enabled = false;
    m_rpm = 0;
}

void Motor::set_speed(short rpm) noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    if (m_enabled) {
        m_rpm = limit(rpm);
    } else {
        ++m_error_count;
    }
}

short Motor::limit(short rpm) const noexcept {
    // Private function, mutex is already locked
    if (rpm < LOWER_SPEED_LIMIT) {
        return LOWER_SPEED_LIMIT;
    } else if (rpm > UPPER_SPEED_LIMIT) {
        return UPPER_SPEED_LIMIT;
    }
    return rpm;
}

void Motor::step() noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    m_accumulated_use += static_cast<float>(std::abs(m_rpm));
    m_use_increments += 1.0f;
}

void Motor::update_state_of_charge() noexcept {
    const std::lock_guard<std::mutex> lock{m_mutex};
    const float average_usage = m_accumulated_use / m_use_increments;
    const float charge_decrease = average_usage / PER_SECOND_FACTOR;
    m_charge -= charge_decrease;
    if (m_charge <= 0.0f) {
        m_charge = 0.0f; // nothing left in the battery
        m_rpm = 0;
        m_enabled = false;
        set_time_to_stop();
    }
    m_accumulated_use = 0.0f;
    m_use_increments = 0.0f;
}

} // namespace ta
