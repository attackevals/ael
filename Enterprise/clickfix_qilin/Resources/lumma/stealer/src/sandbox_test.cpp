/*
 * This file provides unit tests for mouse position verification.
 */

#include "sandbox.hpp"
#include <gtest/gtest.h>

#define EPSILON 0.0001

inline bool _compare_double(double a, double b) {
    return fabs(a - b) < EPSILON;
}

TEST(SandboxTests, TestPositionEq) {
    POINT a = {1, 2};
    POINT b = {1, 2};
    POINT c = {1, 3};
    POINT d = {0, 2};
    POINT e = {10, 10};

    EXPECT_TRUE(_position_eq(&a, &b));
    EXPECT_TRUE(_position_eq(&b, &a));
    EXPECT_TRUE(_position_eq(&a, &a));
    EXPECT_TRUE(_position_eq(&b, &b));
    EXPECT_FALSE(_position_eq(&a, &c));
    EXPECT_FALSE(_position_eq(&c, &a));
    EXPECT_FALSE(_position_eq(&b, &c));
    EXPECT_FALSE(_position_eq(&c, &b));
    EXPECT_FALSE(_position_eq(&b, &d));
    EXPECT_FALSE(_position_eq(&d, &b));
    EXPECT_FALSE(_position_eq(&b, &e));
    EXPECT_FALSE(_position_eq(&e, &b));
}

TEST(SandboxTests, TestGetMagnitude) {
    VECTOR a = {3, 4};
    VECTOR b = {1, 1};
    VECTOR c = {5, 0};
    VECTOR d = {12, 14};

    EXPECT_TRUE(_compare_double(_get_magnitude(&a), 5));
    EXPECT_TRUE(_compare_double(_get_magnitude(&b), 1.41421356237));
    EXPECT_TRUE(_compare_double(_get_magnitude(&c), 5));
    EXPECT_TRUE(_compare_double(_get_magnitude(&d), 18.439088914585775));
}

TEST(SandboxTests, TestDotProduct) {
    VECTOR a = {3, 4};
    VECTOR b = {1, 1};
    VECTOR c = {5, 0};
    VECTOR d = {12, 14};

    EXPECT_EQ(_dot_product(&a, &a), 25);
    EXPECT_EQ(_dot_product(&a, &b), 7);
    EXPECT_EQ(_dot_product(&a, &c), 15);
    EXPECT_EQ(_dot_product(&a, &d), 92);
    EXPECT_EQ(_dot_product(&b, &a), 7);
    EXPECT_EQ(_dot_product(&b, &b), 2);
    EXPECT_EQ(_dot_product(&b, &c), 5);
    EXPECT_EQ(_dot_product(&b, &d), 26);
    EXPECT_EQ(_dot_product(&c, &a), 15);
    EXPECT_EQ(_dot_product(&c, &b), 5);
    EXPECT_EQ(_dot_product(&c, &c), 25);
    EXPECT_EQ(_dot_product(&c, &d), 60);
}

TEST(SandboxTests, TestGetAngle) {
    VECTOR a = {3, 4};
    VECTOR b = {1, 1};
    VECTOR c = {5, 0};
    VECTOR d = {12, 14};
    VECTOR e = {-3, -4};
    VECTOR f = {0, 10};

    EXPECT_TRUE(_compare_double(_get_angle(&a, &b), 8.130102354155979));
    EXPECT_TRUE(_compare_double(_get_angle(&b, &a), 8.130102354155979));
    EXPECT_TRUE(_compare_double(_get_angle(&a, &a), 0));
    EXPECT_TRUE(_compare_double(_get_angle(&a, &e), 180.0));
    EXPECT_TRUE(_compare_double(_get_angle(&e, &a), 180.0));
    EXPECT_TRUE(_compare_double(_get_angle(&b, &e), 171.869897645844021));
    EXPECT_TRUE(_compare_double(_get_angle(&e, &b), 171.869897645844021));
    EXPECT_TRUE(_compare_double(_get_angle(&c, &f), 90.0));
    EXPECT_TRUE(_compare_double(_get_angle(&f, &c), 90.0));
    EXPECT_TRUE(_compare_double(_get_angle(&b, &c), 45.0));
    EXPECT_TRUE(_compare_double(_get_angle(&c, &b), 45.0));
    EXPECT_TRUE(_compare_double(_get_angle(&d, &e), 176.268603000839553));
    EXPECT_TRUE(_compare_double(_get_angle(&e, &d), 176.268603000839553));
}

TEST(SandboxTests, TestVerifyMousePositions) {
    POINT a = {0, 0};
    POINT b = {1, 1};
    POINT c = {2, 2};
    POINT d = {3, 3};
    POINT e = {4, 4};
    
    // Test duplicate positions
    POINT pos[5] = {a, a, a, a, a};
    POINT pos2[5] = {a, b, c, a, a};
    POINT pos3[5] = {a, a, b, b, a};
    EXPECT_FALSE(VerifyMousePositions(pos));
    EXPECT_FALSE(VerifyMousePositions(pos2));
    EXPECT_FALSE(VerifyMousePositions(pos3));

    // Test smooth 0-degree line
    POINT pos4[5] = {a, b, c, d, e};
    EXPECT_TRUE(VerifyMousePositions(pos4));

    // Test just under 45 degrees
    POINT a2 = {0, 0};
    POINT b2 = {100, 0};
    POINT c2 = {200, 99};
    POINT d2 = {300, 99};
    POINT e2 = {400, 198};
    POINT pos5[5] = {a2, b2, c2, d2, e2};
    EXPECT_TRUE(VerifyMousePositions(pos5));

    // Test just over 45 degrees at the end
    POINT a3 = {0, 0};
    POINT b3 = {100, 0};
    POINT c3 = {200, 99};
    POINT d3 = {300, 99};
    POINT e3 = {400, 200};
    POINT pos6[5] = {a3, b3, c3, d3, e3};
    EXPECT_FALSE(VerifyMousePositions(pos6));

    // Test 180 degrees
    POINT a4 = {0, 0};
    POINT b4 = {100, 0};
    POINT c4 = {0, 0};
    POINT d4 = {0, 100};
    POINT e4 = {0, 0};
    POINT pos7[5] = {a4, b4, c4, d4, e4};
    EXPECT_FALSE(VerifyMousePositions(pos7));
}