#include <gtest/gtest.h>
#include <memory>

#include "array.h"
#include "rectangle.h"
#include "rhomb.h"      
#include "trapezoid.h"


TEST(ArrayTest, ConstructorAndBasicOperations) {
    Array<int> arr;
    EXPECT_EQ(arr.getSize(), 0);
    EXPECT_EQ(arr.getCapacity(), 2);
    EXPECT_TRUE(arr.isEmpty());
    
    arr.push(10);
    EXPECT_EQ(arr.getSize(), 1);
    EXPECT_FALSE(arr.isEmpty());
    EXPECT_EQ(arr[0], 10);
    
    arr.push(20);
    arr.push(30); // Должно вызвать resize
    EXPECT_EQ(arr.getSize(), 3);
    EXPECT_GE(arr.getCapacity(), 3);
}

TEST(ArrayTest, CopyAndMove) {
    Array<int> arr1;
    arr1.push(1);
    arr1.push(2);
    arr1.push(3);
    
    // Конструктор копирования
    Array<int> arr2(arr1);
    EXPECT_EQ(arr2.getSize(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
    
    // Оператор перемещения
    Array<int> arr3(std::move(arr1));
    EXPECT_EQ(arr3.getSize(), 3);
    EXPECT_EQ(arr1.getSize(), 0);
    EXPECT_EQ(arr1.getCapacity(), 0);
}

TEST(ArrayTest, EraseElement) {
    Array<int> arr;
    arr.push(10);
    arr.push(20);
    arr.push(30);
    arr.push(40);
    
    EXPECT_EQ(arr.getSize(), 4);
    
    arr.erase(1); // Удаляем 20
    EXPECT_EQ(arr.getSize(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 30);
    EXPECT_EQ(arr[2], 40);
    
    // Проверка исключения при неверном индексе
    EXPECT_THROW(arr.erase(10), std::out_of_range);
    EXPECT_THROW(arr.erase(-1), std::out_of_range);
}

TEST(ArrayTest, AccessOperators) {
    Array<std::string> arr;
    arr.push("Hello");
    arr.push("World");
    
    EXPECT_EQ(arr[0], "Hello");
    EXPECT_EQ(arr[1], "World");
    
    arr[0] = "Hi";
    EXPECT_EQ(arr[0], "Hi");
    
    // Проверка const версии
    const Array<std::string>& carr = arr;
    EXPECT_EQ(carr[1], "World");
    
    // Проверка исключений
    EXPECT_THROW(arr[10], std::out_of_range);
    EXPECT_THROW(carr[10], std::out_of_range);
}

TEST(ArrayTest, WithFigures) {
    Array<std::shared_ptr<Figure<int>>> figures;
    
    auto rect = std::make_shared<Rectangle<int>>();
    auto rhomb = std::make_shared<Rhombus<int>>();
    auto trap = std::make_shared<Trapezoid<int>>();
    
    figures.push(rect);
    figures.push(rhomb);
    figures.push(trap);
    
    EXPECT_EQ(figures.getSize(), 3);
    
    // Проверяем, что фигуры сохранили свой тип
    EXPECT_NO_THROW(dynamic_cast<Rectangle<int>&>(*figures[0]));
    EXPECT_NO_THROW(dynamic_cast<Rhombus<int>&>(*figures[1]));
    EXPECT_NO_THROW(dynamic_cast<Trapezoid<int>&>(*figures[2]));
    
    // Удаляем средний элемент
    figures.erase(1);
    EXPECT_EQ(figures.getSize(), 2);
    EXPECT_NO_THROW(dynamic_cast<Rectangle<int>&>(*figures[0]));
    EXPECT_NO_THROW(dynamic_cast<Trapezoid<int>&>(*figures[1]));
}

TEST(ArrayTest, MoveSemanticsOnResize) {
    Array<std::string> arr;
    
    // Заполняем до начальной capacity (2)
    arr.push("First");
    arr.push("Second");
    
    // При добавлении третьего элемента происходит resize с перемещением
    arr.push("Third");
    
    EXPECT_EQ(arr.getSize(), 3);
    EXPECT_EQ(arr[0], "First");
    EXPECT_EQ(arr[1], "Second");
    EXPECT_EQ(arr[2], "Third");
}

TEST(ArrayTest, TotalAreaCalculation) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    figures.push(std::make_shared<Rectangle<double>>(
        Point<double>(0, 0),
        Point<double>(2, 0),
        Point<double>(2, 2),
        Point<double>(0, 2)
    )); // Площадь = 4
    
    figures.push(std::make_shared<Rectangle<double>>(
        Point<double>(0, 0),
        Point<double>(3, 0),
        Point<double>(3, 1),
        Point<double>(0, 1)
    )); // Площадь = 3
    
    double totalArea = 0.0;
    for (size_t i = 0; i < figures.getSize(); ++i) {
        totalArea += static_cast<double>(*figures[i]);
    }
    
    EXPECT_DOUBLE_EQ(totalArea, 7.0);
}