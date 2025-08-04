#include "runner.hpp"
#include <iostream>

namespace ta {

void ControllerRunner::start() noexcept {
    // std::thread controller_thread(&ControllerRunner::run, this);
    // std::swap(m_thread, controller_thread);
}

void ControllerRunner::stop() noexcept {
    m_thread.join();
}

void ControllerRunner::run() noexcept {
    using std::chrono::operator""ms;
    auto next_step_time = std::chrono::high_resolution_clock::now() + 100ms;
    std::cout << "remaining commands = " << m_controller.remaining_commands() << "\n";
    while (m_controller.remaining_commands() > 0U) {
        const auto command = m_controller.next();
        m_channel.send(command);
        std::this_thread::sleep_until(next_step_time);
        next_step_time += 100ms;
    }
}

}
