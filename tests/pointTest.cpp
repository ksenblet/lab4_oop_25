#include <gtest/gtest.h>

#include "point.h"

TEST(PointTest, ConstructorAndGetters) {
    Point<int> p1(5, 10);
    EXPECT_EQ(p1.getX(), 5);
    EXPECT_EQ(p1.getY(), 10);
    
    Point<double> p2(3.14, 2.71);
    EXPECT_DOUBLE_EQ(p2.getX(), 3.14);
    EXPECT_DOUBLE_EQ(p2.getY(), 2.71);
}

TEST(PointTest, Setters) {
    Point<int> p;
    p.setX(42);
    p.setY(24);
    EXPECT_EQ(p.getX(), 42);
    EXPECT_EQ(p.getY(), 24);
}

TEST(PointTest, EqualityOperators) {
    Point<int> p1(1, 2);
    Point<int> p2(1, 2);
    Point<int> p3(3, 4);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
    EXPECT_TRUE(p1 != p3);
    EXPECT_FALSE(p1 != p2);
}

TEST(PointTest, IOStreamOperators) {
    Point<int> p(7, 8);
    std::stringstream ss;
    ss << p;
    EXPECT_EQ(ss.str(), "(7, 8)");
    
    Point<int> p2;
    std::stringstream ss2("15 20");
    ss2 >> p2;
    EXPECT_EQ(p2.getX(), 15);
    EXPECT_EQ(p2.getY(), 20);
}

TEST(PointTest, ScalarConcept) {
    Point<int> pi;
    Point<double> pd;
    Point<float> pf;
}