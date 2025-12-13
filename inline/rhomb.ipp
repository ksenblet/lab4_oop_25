#include <cmath> 

template<Scalar T>
Rhombus<T>::Rhombus() {
    this->vCount = 4;
    this->v = std::make_unique<Point<T>[]>(4);  
    this->v[0] = Point<T>(0, 1);
    this->v[1] = Point<T>(1, 0);
    this->v[2] = Point<T>(0, -1);
    this->v[3] = Point<T>(-1, 0);
}

template<Scalar T>
Rhombus<T>::Rhombus(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4) {
    this->vCount = 4;
    this->v = std::make_unique<Point<T>[]>(4);  
    this->v[0] = p1;
    this->v[1] = p2;
    this->v[2] = p3;
    this->v[3] = p4;
}

template<Scalar T>
Rhombus<T>::operator double() const {
    double dx1 = static_cast<double>(this->v[2].getX()) - static_cast<double>(this->v[0].getX());
    double dy1 = static_cast<double>(this->v[2].getY()) - static_cast<double>(this->v[0].getY());
    double dx2 = static_cast<double>(this->v[3].getX()) - static_cast<double>(this->v[1].getX());
    double dy2 = static_cast<double>(this->v[3].getY()) - static_cast<double>(this->v[1].getY());
    
    double d1 = std::sqrt(dx1 * dx1 + dy1 * dy1);
    double d2 = std::sqrt(dx2 * dx2 + dy2 * dy2);
    
    return (d1 * d2) / 2.0;
}

template<Scalar T>
bool Rhombus<T>::operator==(const Figure<T>& other) const {
    const Rhombus<T>* otherRhomb = dynamic_cast<const Rhombus<T>*>(&other);
    if (!otherRhomb) return false;
    for (size_t i = 0; i < this->vCount; ++i) {
        if (this->v[i] != otherRhomb->v[i]) return false;
    }
    return true;
}

template<Scalar T>
Rhombus<T>& Rhombus<T>::operator=(const Figure<T>& other) {
    const Rhombus<T>* otherRhomb = dynamic_cast<const Rhombus<T>*>(&other);
    if (this != &other && otherRhomb) {
        this->vCount = otherRhomb->vCount;
        this->v = std::make_unique<Point<T>[]>(this->vCount);  
        for (size_t i = 0; i < this->vCount; ++i) {
            this->v[i] = otherRhomb->v[i];
        }
    }
    return *this;
}