#include "ipc/channel.hpp"

#include "gtest/gtest.h"

TEST(Channel, send_one) {
    ta::Channel uut;
    EXPECT_TRUE(uut.empty());
    uut.send(ta::EnableCommand{});
    EXPECT_FALSE(uut.empty());
}

TEST(Channel, receive) {
    ta::Channel uut;
    uut.send(ta::SpeedCommand{-3000});
    {
        const auto command = uut.receive();
        ASSERT_TRUE(std::holds_alternative<ta::SpeedCommand>(command));
        EXPECT_EQ(-3000, std::get<ta::SpeedCommand>(command).rpm());
    }
    EXPECT_TRUE(uut.empty());
    {
        const auto command = uut.receive();
        ASSERT_TRUE(std::holds_alternative<ta::NoCommand>(command));
    }
}

TEST(Channel, send_and_receive) {
    ta::Channel uut;
    uut.send(ta::EnableCommand{});
    uut.send(ta::SpeedCommand{-3000});
    uut.send(ta::SpeedCommand{ 3000});
    uut.send(ta::DisableCommand{});

    {
        const auto command = uut.receive();
        ASSERT_TRUE(std::holds_alternative<ta::EnableCommand>(command));
    }
    {
        const auto command = uut.receive();
        ASSERT_TRUE(std::holds_alternative<ta::SpeedCommand>(command));
    }
    {
        const auto command = uut.receive();
        ASSERT_TRUE(std::holds_alternative<ta::SpeedCommand>(command));
    }
    {
        const auto command = uut.receive();
        ASSERT_TRUE(std::holds_alternative<ta::DisableCommand>(command));
    }
    {
        const auto command = uut.receive();
        ASSERT_TRUE(std::holds_alternative<ta::NoCommand>(command));
    }
}
