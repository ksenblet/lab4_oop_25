template <typename T>
Array<T>::Array() : data(new T[capacity], deleter) {}

template <typename T>
Array<T>::Array(const Array& other)
    : size(other.size), capacity(other.capacity), data(new T[capacity], deleter) {
    for (size_t i = 0; i < size; ++i) {
        data[i] = other.data[i];
    }
}

template <typename T>
Array<T>::Array(Array&& other) noexcept
    : size(other.size), capacity(other.capacity), data(std::move(other.data)) {
    other.size = 0;
    other.capacity = 0;
}

template <typename T>
Array<T>& Array<T>::operator=(Array&& other) noexcept {
    if (this != &other) {
        data = std::move(other.data);
        capacity = other.capacity;
        size = other.size;
        other.capacity = 0;
        other.size = 0;
    }
    return *this;
}

template <typename T>
void Array<T>::push(const T& t) {
    if (size >= capacity) {
        resize(capacity * 2);
    }
    data[size++] = t;
}

template <typename T>
void Array<T>::erase(int index) {
    if (index < 0 || static_cast<size_t>(index) >= size) {
        throw std::out_of_range("Index out of range");
    }
    
    for (size_t i = index; i < size - 1; ++i) {
        data[i] = std::move(data[i + 1]);  // перемещением
    }
    --size;
}

template <typename T>
T& Array<T>::operator[](int index) {
    if (index < 0 || static_cast<size_t>(index) >= size) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

template <typename T>
const T& Array<T>::operator[](int index) const {
    if (index < 0 || static_cast<size_t>(index) >= size) {
        throw std::out_of_range("Index out of range");
    }
    return data[index];
}

template <typename T>
size_t Array<T>::getSize() const {
    return size;
}

template <typename T>
size_t Array<T>::getCapacity() const {
    return capacity;
}

template <typename T>
bool Array<T>::isEmpty() const {
    return size == 0;
}

template <typename T>
void Array<T>::resize(size_t newC) {
    if (newC <= capacity) return;
    
    std::shared_ptr<T[]> newData(new T[newC], deleter);
    for (size_t i = 0; i < size; ++i) {
        newData[i] = std::move(data[i]);
    }
    data = newData;
    capacity = newC;
}