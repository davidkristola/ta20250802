
#include "ipc/channel.hpp"
#include "motor/runner.hpp"
#include "controller/runner.hpp"

#include <iostream>
#include <vector>

int main(int argc, char **argv) {
    std::cout << "running\n";
    // The idea here was to have a parser that would read commands from a file
    // and take in the file name from the command line
    std::vector<ta::Command> commands;
    commands.push_back(ta::EnableCommand{});
    commands.push_back(ta::SpeedCommand{-3000});
    commands.push_back(ta::SpeedCommand{-2000});
    commands.push_back(ta::SpeedCommand{-1000});
    commands.push_back(ta::SpeedCommand{ 0000});
    commands.push_back(ta::SpeedCommand{ 1000});
    commands.push_back(ta::SpeedCommand{ 2000});
    commands.push_back(ta::SpeedCommand{ 3000});
    commands.push_back(ta::SpeedCommand{ 2000});
    commands.push_back(ta::SpeedCommand{ 1000});
    commands.push_back(ta::SpeedCommand{ 0000});
    commands.push_back(ta::SpeedCommand{-1000});
    commands.push_back(ta::SpeedCommand{-2000});
    commands.push_back(ta::SpeedCommand{-3000});
    commands.push_back(ta::SpeedCommand{-2000});
    commands.push_back(ta::SpeedCommand{-1000});
    commands.push_back(ta::SpeedCommand{ 0000});
    commands.push_back(ta::SpeedCommand{ 1000});
    commands.push_back(ta::SpeedCommand{ 2000});
    commands.push_back(ta::SpeedCommand{ 3000});
    commands.push_back(ta::SpeedCommand{ 2000});
    commands.push_back(ta::SpeedCommand{ 1000});
    commands.push_back(ta::SpeedCommand{ 0000});
    ta::Channel channel;
    ta::ControllerRunner controller(channel, commands);
    ta::MotorRunner motor(channel, "telemetry.txt");
    motor.start();
    controller.stop();
    return 0;
}
