#pragma once

#include <mutex>

namespace ta {

class Motor
{
    bool m_enabled = false;
    short m_rpm = 0;
    float m_charge = 100.0f;
    uint32_t m_error_count = 0U;
    float m_accumulated_use = 0.0f;
    float m_use_increments = 0.0f;
    mutable std::mutex m_mutex;
public:
    bool is_enabled() const noexcept;
    short rpm() const noexcept;
    float state_of_charge() const noexcept;

    void enable() noexcept;
    void disable() noexcept;
    void set_speed(short rpm) noexcept;

    void step() noexcept; // call at nominal processing rate AFTER setting commands
    void update_state_of_charge() noexcept;

private:
    short limit(short rpm) const noexcept;
};

} // namespace ta
