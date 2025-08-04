#include "motor/formatter.hpp"

#include "gtest/gtest.h"

TEST(Formatter, foo) {
    ta::Formatter uut{0.0f, false, 0, 100.0f};
    EXPECT_EQ("0.00 SEC, MOTOR OFF, 0 RPM, 100% SOC", uut.get());
}
