
#include "motor/motor.hpp"
#include "motor/telemetry.hpp"

#include <iostream>
#include <thread>
#include <chrono>
using namespace std::chrono_literals;

int main(int argc, char **argv) {
    ta::Motor m;
    ta::Telemetry t{"telemetry.txt", m};
    std::cout << "running\n";
    t.start();
    t.emit();
    std::this_thread::sleep_for(2000ms);
    t.emit();
    return 0;
}
