#include "telemetry.hpp"
#include "formatter.hpp"

namespace ta {

Telemetry::Telemetry(std::string filename, Motor& motor) noexcept : m_filename(filename), m_motor(motor) {}

Telemetry::~Telemetry() noexcept
{
    if (m_file.is_open()) {
        m_file.close();
    }
}

void Telemetry::start() noexcept
{
    m_file.open(m_filename.c_str(), std::ios::out | std::ios::app);
    m_start = std::chrono::high_resolution_clock::now();
    m_file << "===============================\n";
}

void Telemetry::emit() noexcept {
    const std::chrono::time_point<std::chrono::high_resolution_clock> now = std::chrono::high_resolution_clock::now();
    const auto delta = std::chrono::duration_cast<std::chrono::milliseconds>(now - m_start);
    ta::Formatter f{static_cast<float>(delta.count()) / 1000.0f, m_motor.is_enabled(), m_motor.rpm(), m_motor.state_of_charge()};
    m_file << f.get() << "\n";
}

} // namespace ta
