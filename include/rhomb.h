#pragma once

#include "figure.h"

template<Scalar T>
class Rhombus : public Figure<T> {
public:
    Rhombus();
    Rhombus(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4);
    
    size_t VertCount() const override { return 4; }
    
    operator double() const override;
    bool operator==(const Figure<T>& other) const override;
    Rhombus<T>& operator=(const Figure<T>& other) override;
};

#include "rhomb.ipp"