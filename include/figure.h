#pragma once

#include <iostream>
#include <memory>

#include "point.h"

template<Scalar T>
class Figure {
public:
    virtual ~Figure() = default;

    void ReadPoints(std::istream& is);
    void PrintPoints(std::ostream& os) const;

    virtual size_t VertCount() const = 0;
    virtual Point<T> GeomCenter() const;
    virtual double AreaFigure() const;
    virtual operator double() const;
    virtual bool operator==(const Figure<T>& other) const;
    virtual Figure<T>& operator=(const Figure<T>& other);

    friend std::istream& operator>>(std::istream& is, Figure<T>& f) {
        f.ReadPoints(is);
        return is;
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Figure<T>& f) {
        f.PrintPoints(os);
        return os;
    }

protected:
    std::unique_ptr<Point<T>[]> v; //умный
    size_t vCount{0};
    double ResultArea() const;
    Point<T> ResultCenter() const;
};

#include "figure.ipp"