#pragma once

#include "ipc/channel.hpp"
#include "controller.hpp"

#include <thread>

namespace ta {

class ControllerRunner {
    Channel& m_channel;
    Controller m_controller;
    std::thread m_thread;
public:
    ControllerRunner(Channel& channel, std::vector<Command>& commands) noexcept : m_channel(channel), m_controller(commands), m_thread(&ControllerRunner::run, this) {}
    void start() noexcept;
    void stop() noexcept;

    void run() noexcept;
};

}
