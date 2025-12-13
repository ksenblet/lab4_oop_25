#include <gtest/gtest.h>
#include <memory>

#include "rectangle.h"
#include "rhomb.h"
#include "trapezoid.h"

TEST(FigureTest, Rectangle) {
    auto rect = std::make_shared<Rectangle<int>>(
        Point<int>(0, 0),
        Point<int>(4, 0),
        Point<int>(4, 3),
        Point<int>(0, 3)
    );
    
    EXPECT_EQ(rect->VertCount(), 4);
    EXPECT_DOUBLE_EQ(static_cast<double>(*rect), 12.0);
    
    auto center = rect->GeomCenter();
    EXPECT_EQ(center.getX(), 2);
    EXPECT_EQ(center.getY(), 1);
    
    // Создаем второй такой же прямоугольник
    auto rect2 = std::make_shared<Rectangle<int>>(
        Point<int>(0, 0),
        Point<int>(4, 0),
        Point<int>(4, 3),
        Point<int>(0, 3)
    );
    EXPECT_TRUE(*rect == *rect2);
    
    // Проверка неравенства разных фигур
    auto rect3 = std::make_shared<Rectangle<int>>(
        Point<int>(0, 0),
        Point<int>(2, 0),
        Point<int>(2, 2),
        Point<int>(0, 2)
    );
    EXPECT_FALSE(*rect == *rect3);
}

TEST(FigureTest, Rhombus) {
    auto rhomb = std::make_shared<Rhombus<double>>(
        Point<double>(0, 1),
        Point<double>(1, 0),
        Point<double>(0, -1),
        Point<double>(-1, 0)
    );
    
    EXPECT_EQ(rhomb->VertCount(), 4);
    EXPECT_NEAR(static_cast<double>(*rhomb), 2.0, 0.001);
    
    auto center = rhomb->GeomCenter();
    EXPECT_DOUBLE_EQ(center.getX(), 0.0);
    EXPECT_DOUBLE_EQ(center.getY(), 0.0);
}

TEST(FigureTest, Trapezoid) {
    auto trap = std::make_shared<Trapezoid<float>>(
        Point<float>(0, 0),
        Point<float>(5, 0),
        Point<float>(4, 3),
        Point<float>(1, 3)
    );
    
    EXPECT_EQ(trap->VertCount(), 4);
    EXPECT_FLOAT_EQ(static_cast<float>(*trap), 12.0f);
    
    // Проверка создания по умолчанию
    auto trap2 = std::make_shared<Trapezoid<float>>();
    EXPECT_EQ(trap2->VertCount(), 4);
}

TEST(FigureTest, DifferentTypes) {
    // Проверяем, что шаблоны работают с разными типами
    auto rectInt = std::make_shared<Rectangle<int>>();
    auto rectDouble = std::make_shared<Rectangle<double>>();
    auto rectFloat = std::make_shared<Rectangle<float>>();
    
    auto rhombInt = std::make_shared<Rhombus<int>>();
    auto rhombDouble = std::make_shared<Rhombus<double>>();
    
    auto trapInt = std::make_shared<Trapezoid<int>>();
    auto trapDouble = std::make_shared<Trapezoid<double>>();
    
    SUCCEED(); // Если скомпилировалось - тест пройден
}

TEST(FigureTest, VirtualFunctions) {
    std::shared_ptr<Figure<int>> fig1 = std::make_shared<Rectangle<int>>();
    std::shared_ptr<Figure<int>> fig2 = std::make_shared<Rhombus<int>>();
    std::shared_ptr<Figure<int>> fig3 = std::make_shared<Trapezoid<int>>();
    
    EXPECT_EQ(fig1->VertCount(), 4);
    EXPECT_EQ(fig2->VertCount(), 4);
    EXPECT_EQ(fig3->VertCount(), 4);
    
    // Проверяем, что виртуальные функции работают
    EXPECT_NO_THROW(fig1->AreaFigure());
    EXPECT_NO_THROW(fig2->AreaFigure());
    EXPECT_NO_THROW(fig3->AreaFigure());
}

TEST(FigureTest, AreaComparison) {
    auto rect = std::make_shared<Rectangle<double>>(
        Point<double>(0, 0),
        Point<double>(5, 0),
        Point<double>(5, 4),
        Point<double>(0, 4)
    );
    
    EXPECT_DOUBLE_EQ(static_cast<double>(*rect), 20.0);
    
    auto trap = std::make_shared<Trapezoid<double>>(
        Point<double>(0, 0),
        Point<double>(6, 0),
        Point<double>(4, 4),
        Point<double>(2, 4)
    );
    
    EXPECT_DOUBLE_EQ(static_cast<double>(*trap), 16.0);
}