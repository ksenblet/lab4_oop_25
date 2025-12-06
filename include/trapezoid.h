#pragma once

#include "figure.h"

template<Scalar T>
class Trapezoid : public Figure<T> {
public:
    Trapezoid();
    Trapezoid(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4);
    
    size_t VertCount() const override { return 4; }
    
    operator double() const override;
    bool operator==(const Figure<T>& other) const override;
    Trapezoid<T>& operator=(const Figure<T>& other) override;
};

#include "trapezoid.ipp"