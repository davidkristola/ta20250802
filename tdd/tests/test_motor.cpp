#include "motor/motor.hpp"

#include "gtest/gtest.h"

TEST(Motor, initial_state) {
    ta::Motor uut;
    EXPECT_FALSE(uut.is_enabled());
    EXPECT_EQ(0, uut.rpm());
    EXPECT_EQ(100.0f, uut.state_of_charge());
}

TEST(Motor, command_enabled) {
    ta::Motor uut;
    uut.enable();
    EXPECT_TRUE(uut.is_enabled());
    EXPECT_EQ(0, uut.rpm());
    EXPECT_EQ(100.0f, uut.state_of_charge());
}

TEST(Motor, command_speed_when_still_disabled) {
    ta::Motor uut;
    uut.set_speed(100);
    EXPECT_FALSE(uut.is_enabled());
    EXPECT_EQ(0, uut.rpm());
    EXPECT_EQ(100.0f, uut.state_of_charge());
}

TEST(Motor, command_speed) {
    ta::Motor uut;
    uut.enable();
    uut.set_speed(100);
    EXPECT_TRUE(uut.is_enabled());
    EXPECT_EQ(100, uut.rpm());
    EXPECT_EQ(100.0f, uut.state_of_charge());
}

TEST(Motor, deplete_charge) {
    ta::Motor uut;
    uut.enable();
    uut.set_speed(100);
    for (int i = 0; i < 9; ++i) uut.step();
    uut.step(true);

    EXPECT_NE(100.0f, uut.state_of_charge());
}
