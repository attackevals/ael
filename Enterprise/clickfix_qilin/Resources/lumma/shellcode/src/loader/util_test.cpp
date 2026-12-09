#include "util.hpp"
#include <gtest/gtest.h>

TEST(ShellcodeUtilTest, TestStrneq) {
    EXPECT_TRUE(pi_strneq(nullptr, nullptr, 3));
    EXPECT_FALSE(pi_strneq(nullptr, "test", 3));
    EXPECT_FALSE(pi_strneq("test", nullptr, 3));
    EXPECT_TRUE(pi_strneq("test", "test", 1));
    EXPECT_TRUE(pi_strneq("test", "test", 2));
    EXPECT_TRUE(pi_strneq("test", "test", 3));
    EXPECT_TRUE(pi_strneq("test", "test", 4));
    EXPECT_TRUE(pi_strneq("test", "test", 5));
    EXPECT_TRUE(pi_strneq("test", "test", 100));
    EXPECT_TRUE(pi_strneq("test", "testtest", 4));
    EXPECT_TRUE(pi_strneq("testtest", "test", 4));
    EXPECT_FALSE(pi_strneq("test", "testtest", 5));
    EXPECT_FALSE(pi_strneq("testtest", "test", 5));
    EXPECT_FALSE(pi_strneq("test", "a", 1));
    EXPECT_FALSE(pi_strneq("test", "a", 2));
    EXPECT_FALSE(pi_strneq("test", "a", 3));
    EXPECT_FALSE(pi_strneq("a", "test", 4));
    EXPECT_FALSE(pi_strneq("test", "a", 5));
    EXPECT_FALSE(pi_strneq("test", "a", 6));
    EXPECT_FALSE(pi_strneq("test", "nottest", 1));
    EXPECT_FALSE(pi_strneq("test", "nottest", 2));
    EXPECT_FALSE(pi_strneq("test", "nottest", 3));
    EXPECT_FALSE(pi_strneq("nottest", "test", 4));
    EXPECT_FALSE(pi_strneq("test", "nottest", 5));
    EXPECT_FALSE(pi_strneq("test", "nottest", 6));
}