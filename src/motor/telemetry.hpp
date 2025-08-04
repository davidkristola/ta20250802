#pragma once

#include "motor.hpp"

#include <string>
#include <fstream>
#include <chrono>

namespace ta {

class Telemetry {
    std::string m_filename;
    Motor& m_motor;
    std::ofstream m_file;
    std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
public:
    Telemetry(std::string filename, Motor& motor) noexcept;
    ~Telemetry() noexcept;
    void start() noexcept;
    void emit() noexcept;
};

} // namespace ta
