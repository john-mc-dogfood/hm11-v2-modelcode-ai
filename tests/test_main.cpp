// HM11 Driver - Basic Test Runner
// This file serves as a minimal test to verify the build system is working correctly.

#include <gtest/gtest.h>

// Basic sanity test to verify Google Test is working
TEST(BuildSystemTest, BasicTest) {
    EXPECT_EQ(1 + 1, 2);
    EXPECT_TRUE(true);
}

// Test that C++20 features are available
TEST(BuildSystemTest, Cpp20Features) {
    // Test constexpr if (C++17, but verify compilation)
    constexpr int value = 10;
    if constexpr (value > 5) {
        EXPECT_GT(value, 5);
    }

    // Test designated initializers (C++20)
    struct Point {
        int x;
        int y;
    };
    Point p{.x = 1, .y = 2};
    EXPECT_EQ(p.x, 1);
    EXPECT_EQ(p.y, 2);
}

// Google Test provides its own main() function via gtest_main
// No need to define main() here
