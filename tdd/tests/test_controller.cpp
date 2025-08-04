#include "controller/controller.hpp"

#include "gtest/gtest.h"

TEST(Controller, empty_list) {
    std::vector<ta::Command> command_list{};
    ta::Controller uut{command_list};
    EXPECT_EQ(0, uut.remaining_commands());
}

TEST(Controller, with_list) {
    std::vector<ta::Command> command_list{ta::NoCommand{}, ta::EnableCommand{}};
    ta::Controller uut{command_list};
    EXPECT_EQ(2, uut.remaining_commands());
}

TEST(Controller, check_order) {
    std::vector<ta::Command> command_list{ta::NoCommand{}, ta::EnableCommand{}};
    ta::Controller uut{command_list};
    {
        const auto command = uut.next();
        EXPECT_TRUE(std::holds_alternative<ta::NoCommand>(command));
    }
    {
        const auto command = uut.next();
        EXPECT_TRUE(std::holds_alternative<ta::EnableCommand>(command));
    }
    EXPECT_EQ(0, uut.remaining_commands());
    {
        const auto command = uut.next();
        EXPECT_TRUE(std::holds_alternative<ta::NoCommand>(command));
    }
}
