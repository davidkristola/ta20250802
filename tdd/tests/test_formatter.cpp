#include "motor/formatter.hpp"

#include "gtest/gtest.h"

TEST(Formatter, zero) {
    ta::Formatter uut{0.0f, false, 0, 100.0f};
    EXPECT_EQ("0.00 SEC, MOTOR OFF,     0 RPM, 100% SOC", uut.get());
}

TEST(Formatter, one) {
    ta::Formatter uut{0.14f, true, 0, 99.0f};
    EXPECT_EQ("0.14 SEC, MOTOR  ON,     0 RPM,  99% SOC", uut.get());
}

TEST(Formatter, two) {
    ta::Formatter uut{10.0f, true, -2000, 8.3f};
    EXPECT_EQ("10.00 SEC, MOTOR  ON, -2000 RPM,   8% SOC", uut.get());
}

TEST(Formatter, three) {
    ta::Formatter uut{100.0f, false, -0, 0.0f};
    EXPECT_EQ("100.00 SEC, MOTOR OFF,     0 RPM,   0% SOC", uut.get());
}
