#include "ipc/commands.hpp"

#include "gtest/gtest.h"
#include <variant>

TEST(Commands, enable) {
    ta::EnableCommand uut;
}

TEST(Commands, disable) {
    ta::DisableCommand uut;
}

TEST(Commands, speed) {
    ta::SpeedCommand uut{100};
    EXPECT_EQ(100, uut.rpm());
}

TEST(Commands, nothing) {
    ta::NoCommand uut;
}

TEST(Commands, Variant) {
    ta::Command uut;
    uut = ta::SpeedCommand{100};
    EXPECT_FALSE(std::holds_alternative<ta::EnableCommand>(uut));
    EXPECT_FALSE(std::holds_alternative<ta::DisableCommand>(uut));
    EXPECT_TRUE(std::holds_alternative<ta::SpeedCommand>(uut));
    EXPECT_FALSE(std::holds_alternative<ta::NoCommand>(uut));
}
