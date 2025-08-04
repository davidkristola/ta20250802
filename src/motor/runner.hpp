#pragma once

#include "ipc/channel.hpp"
#include "motor.hpp"
#include "telemetry.hpp"

#include <string>
#include <cstdint>

namespace ta {

class MotorRunner {
    Channel& m_channel;
    Motor m_motor;
    Telemetry m_telemetry;
public:
    MotorRunner(Channel& channel, std::string filename) noexcept : m_channel(channel), m_motor(), m_telemetry(filename, m_motor) {}
    void start() noexcept;

    void run_motor() noexcept; // 10 Hz (includes 1 Hz SOC update)
    void run_telemetry() noexcept; // 7 Hz

    void step_motor(uint32_t step) noexcept; // 10 Hz (includes 1 Hz SOC update)
    void step_telemetry() noexcept; // 7 Hz
};

}
