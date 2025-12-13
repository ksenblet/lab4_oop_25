#pragma once

#include <concepts>
#include <iostream>

template <typename T>
concept Scalar = std::is_arithmetic_v<T>;

template <Scalar T>
class Point {
public:
    Point() = default;
    Point(T xVal, T yVal);

    T getX() const;
    T getY() const;

    void setX(T newX);
    void setY(T newY);

    bool operator==(const Point<T>& other) const;
    bool operator!=(const Point<T>& other) const;
    
    friend std::istream& operator>>(std::istream& is, Point<T>& p) {
        is >> p.x >> p.y;
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Point<T>& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }

private:
    T x{0}, y{0};
};

#include "point.ipp"