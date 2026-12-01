#include <gtest/gtest.h>
#include <stdexcept>
#include "models/Group.h"

TEST(GroupTest, CreateGroup)
{
    Group group(1, "25943");

    EXPECT_EQ(group.getId(), 1);
    EXPECT_EQ(group.getName(), "25943");
}

TEST(GroupTest, ChangeName)
{
    Group group(1, "25943");

    group.setName("25944");

    EXPECT_EQ(group.getName(), "25944");
}

TEST(GroupTest, InvalidId)
{
    EXPECT_THROW(Group(0, "25943"),
                 std::invalid_argument);

    EXPECT_THROW(Group(-1, "25943"),
                 std::invalid_argument);
}

TEST(GroupTest, EmptyName)
{
    EXPECT_THROW(Group(1, ""),
                 std::invalid_argument);

    EXPECT_THROW(Group(1, "   "),
                 std::invalid_argument);
}

TEST(GroupTest, KeepOldName)
{
    Group group(1, "25943");

    EXPECT_THROW(group.setName(""),
                 std::invalid_argument);

    EXPECT_EQ(group.getName(), "25943");
}