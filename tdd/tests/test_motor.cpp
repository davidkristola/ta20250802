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
    for (int i = 0; i < 10; ++i) uut.step();
    uut.update_state_of_charge();

    EXPECT_EQ((100.0f - (100.0f / 250.0f)), uut.state_of_charge());
}

TEST(Motor, speed_goes_to_zero_on_disable) {
    ta::Motor uut;
    uut.enable();
    uut.step();
    uut.set_speed(100);
    uut.step();
    uut.disable();
    uut.step();
    EXPECT_FALSE(uut.is_enabled());
    EXPECT_EQ(0, uut.rpm());
}

TEST(Motor, speed_limit_high) {
    ta::Motor uut;
    uut.enable();
    uut.step();
    uut.set_speed(2001);
    uut.step();
    EXPECT_EQ(2000, uut.rpm());
}

TEST(Motor, speed_limit_low) {
    ta::Motor uut;
    uut.enable();
    uut.step();
    uut.set_speed(-2001);
    uut.step();
    EXPECT_EQ(-2000, uut.rpm());
}

TEST(Motor, complex_discharge_profile) {
    ta::Motor uut;
    uut.enable();
    uut.set_speed(100);
    uut.step();
    uut.step();
    uut.step();
    uut.set_speed(0);
    uut.step();
    uut.step();
    uut.step();
    uut.step();
    uut.set_speed(-100);
    uut.step();
    uut.step();
    uut.step();
    uut.update_state_of_charge();

    EXPECT_EQ((100.0f - (60.0f / 250.0f)), uut.state_of_charge());
}
