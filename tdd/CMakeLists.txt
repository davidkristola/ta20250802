cmake_minimum_required(VERSION 4.0)
project(technical_assessment_tests)

set(CMAKE_CXX_STANDARD 17)

find_package(GTest REQUIRED)

set(source_files
    ../src/motor/motor.cpp
    ../src/motor/formatter.cpp
    ../src/motor/signal.cpp
    ../src/controller/controller.cpp
    ../src/ipc/channel.cpp
    tests/test_motor.cpp
    tests/test_formatter.cpp
    tests/test_controller.cpp
    tests/test_commands.cpp
    tests/test_channel.cpp
)

add_executable(technical_assessment_tests main.cpp "${source_files}")
target_link_libraries(technical_assessment_tests GTest::gtest)
include_directories("../src")
