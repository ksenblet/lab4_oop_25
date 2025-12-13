#include <cmath>

template<Scalar T>
void Figure<T>::ReadPoints(std::istream& is) {
    vCount = VertCount();
    v = std::unique_ptr<Point<T>[]>(new Point<T>[vCount]);
    for (size_t i = 0; i < vCount; ++i) {
        is >> v[i];
    }
}

template<Scalar T>
void Figure<T>::PrintPoints(std::ostream& os) const {
    for (size_t i = 0; i < vCount; ++i) {
        os << v[i] << " ";
    }
}

template<Scalar T>
bool Figure<T>::operator==(const Figure<T>& other) const {
    if (vCount != other.vCount) return false;
    for (size_t i = 0; i < vCount; ++i) {
        if (v[i] != other.v[i]) return false;
    }
    return true;
}

template<Scalar T>
Figure<T>::operator double() const {
    return AreaFigure();
}

template<Scalar T>
Figure<T>& Figure<T>::operator=(const Figure<T>& other) {
    if (this != &other) {
        vCount = other.vCount;
        v = std::unique_ptr<Point<T>[]>(new Point<T>[vCount]);
        for (size_t i = 0; i < vCount; ++i) {
            v[i] = other.v[i];
        }
    }
    return *this;
}

template<Scalar T>
Point<T> Figure<T>::GeomCenter() const {
    return ResultCenter();
}

template<Scalar T>
double Figure<T>::AreaFigure() const {
    return ResultArea();
}

template<Scalar T>
double Figure<T>::ResultArea() const {
    double area = 0.0;
    for (size_t i = 0; i < vCount; ++i) {
        size_t j = (i + 1) % vCount;
        area += v[i].getX() * v[j].getY();
        area -= v[j].getX() * v[i].getY();
    }
    return std::abs(area) / 2.0;
}

template<Scalar T>
Point<T> Figure<T>::ResultCenter() const {
    T centerX = 0, centerY = 0;
    for (size_t i = 0; i < vCount; ++i) {
        centerX += v[i].getX();
        centerY += v[i].getY();
    }
    return Point<T>(centerX / vCount, centerY / vCount);
}