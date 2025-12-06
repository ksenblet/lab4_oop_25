template<Scalar T>
Rectangle<T>::Rectangle() {
    this->vCount = 4;
    this->v = std::make_unique<Point<T>[]>(4); 
    this->v[0] = Point<T>(0, 0);
    this->v[1] = Point<T>(1, 0);
    this->v[2] = Point<T>(1, 1);
    this->v[3] = Point<T>(0, 1);
}

template<Scalar T>
Rectangle<T>::Rectangle(Point<T> p1, Point<T> p2, Point<T> p3, Point<T> p4) {
    this->vCount = 4;
    this->v = std::make_unique<Point<T>[]>(4); 
    this->v[0] = p1;
    this->v[1] = p2;
    this->v[2] = p3;
    this->v[3] = p4;
}

template<Scalar T>
Rectangle<T>::operator double() const {
    double width = std::abs(static_cast<double>(this->v[1].getX()) - static_cast<double>(this->v[0].getX()));
    double height = std::abs(static_cast<double>(this->v[2].getY()) - static_cast<double>(this->v[1].getY()));
    return width * height;
}

template<Scalar T>
bool Rectangle<T>::operator==(const Figure<T>& other) const {
    const Rectangle<T>* otherRect = dynamic_cast<const Rectangle<T>*>(&other);
    if (!otherRect) return false;
    for (size_t i = 0; i < this->vCount; ++i) {
        if (this->v[i] != otherRect->v[i]) return false;
    }
    return true;
}

template<Scalar T>
Rectangle<T>& Rectangle<T>::operator=(const Figure<T>& other) {
    const Rectangle<T>* otherRect = dynamic_cast<const Rectangle<T>*>(&other);
    if (this != &other && otherRect) {
        this->vCount = otherRect->vCount;
        this->v = std::make_unique<Point<T>[]>(this->vCount);  
        for (size_t i = 0; i < this->vCount; ++i) {
            this->v[i] = otherRect->v[i];
        }
    }
    return *this;
}