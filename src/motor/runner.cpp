#include "runner.hpp"
#include "signal.hpp"

#include <thread>
#include <variant>

namespace ta {

void MotorRunner::start() noexcept {
    using std::chrono::operator""ms;
    std::this_thread::sleep_for(10ms);
    std::thread motor(&MotorRunner::run_motor, this);
    std::thread telemetry(&MotorRunner::run_telemetry, this);
    motor.join();
    telemetry.join();
}

void MotorRunner::run_motor() noexcept {
    using std::chrono::operator""ms;
    auto next_step_time = std::chrono::high_resolution_clock::now() + 100ms;
    uint32_t step = 0U;
    while (not time_to_stop()) {
        step_motor(step++);
        std::this_thread::sleep_until(next_step_time);
        next_step_time += 100ms;
    }
}

void MotorRunner::run_telemetry() noexcept {
    m_telemetry.start();
    using std::chrono::operator""ns;
    auto next_step_time = std::chrono::high_resolution_clock::now() + 142857142.85714286ns;
    while (not time_to_stop()) {
        step_telemetry();
        std::this_thread::sleep_until(next_step_time);
        next_step_time += 142857142.85714286ns;
    }
}

void MotorRunner::step_motor(uint32_t step) noexcept {
    // check channel
    if (not m_channel.empty()) {
        const auto command = m_channel.receive();
        if (std::holds_alternative<ta::EnableCommand>(command)) {
            m_motor.enable();
        } else if (std::holds_alternative<ta::DisableCommand>(command)) {
            m_motor.disable();
        } else if (std::holds_alternative<ta::SpeedCommand>(command)) {
            m_motor.set_speed(std::get<ta::SpeedCommand>(command).rpm());
        }
    } else {
        // check special exit criteria
        // But not too early because there could be
        // a data race with the controller thread.
        if ((step > 1U) && (m_motor.rpm() == 0)) {
            set_time_to_stop();
        }
    }
    m_motor.step();
    if ((step % 10U) == 0U) {
        m_motor.update_state_of_charge();
    }
}

void MotorRunner::step_telemetry() noexcept {
    m_telemetry.emit();
}

}
