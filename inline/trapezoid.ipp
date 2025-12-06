template<Scalar T>
Trapezoid<T>::Trapezoid() {
    this->vCount = 4;
    this->v = std::make_unique<Point<T>[]>(4);  
    this->v[0] = Point<T>(0, 0);
    this->v[1] = Point<T>(3, 0);
    this->v[2] = Point<T>(2, 2);
    this->v[3] = Point<T>(1, 2);
}

template<Scalar T>
Trapezoid<T>::Trapezoid(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4) {
    this->vCount = 4;
    this->v = std::make_unique<Point<T>[]>(4);  
    this->v[0] = p1;
    this->v[1] = p2;
    this->v[2] = p3;
    this->v[3] = p4;
}

template<Scalar T>
Trapezoid<T>::operator double() const {
    double base1 = std::abs(static_cast<double>(this->v[1].getX()) - static_cast<double>(this->v[0].getX()));
    double base2 = std::abs(static_cast<double>(this->v[2].getX()) - static_cast<double>(this->v[3].getX()));
    double height = std::abs(static_cast<double>(this->v[2].getY()) - static_cast<double>(this->v[1].getY()));
    return (base1 + base2) * height / 2.0;
}

template<Scalar T>
bool Trapezoid<T>::operator==(const Figure<T>& other) const {
    const Trapezoid<T>* otherTrap = dynamic_cast<const Trapezoid<T>*>(&other);
    if (!otherTrap) return false;
    for (size_t i = 0; i < this->vCount; ++i) {
        if (this->v[i] != otherTrap->v[i]) return false;
    }
    return true;
}

template<Scalar T>
Trapezoid<T>& Trapezoid<T>::operator=(const Figure<T>& other) {
    const Trapezoid<T>* otherTrap = dynamic_cast<const Trapezoid<T>*>(&other);
    if (this != &other && otherTrap) {
        this->vCount = otherTrap->vCount;
        this->v = std::make_unique<Point<T>[]>(this->vCount); 
        for (size_t i = 0; i < this->vCount; ++i) {
            this->v[i] = otherTrap->v[i];
        }
    }
    return *this;
}