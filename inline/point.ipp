template <Scalar T>
Point<T>::Point(T xVal, T yVal) : x(xVal), y(yVal) {}

template <Scalar T>
T Point<T>::getX() const {
    return x;
}

template <Scalar T>
T Point<T>::getY() const {
    return y;
}

template <Scalar T>
void Point<T>::setX(T newX) {
    x = newX;
}

template <Scalar T>
void Point<T>::setY(T newY) {
    y = newY;
}

template <Scalar T>
bool Point<T>::operator==(const Point<T>& other) const {
    return x == other.x && y == other.y;
}

template <Scalar T>
bool Point<T>::operator!=(const Point<T>& other) const {
    return !(*this == other);
}