#pragma once

template <typename T>
class DynamicArray {
private:
T* data;
int count;
int capacity;

void grow() {
    int newCapacity = capacity * 2;
    T* newData = new T[newCapacity];
    for (int i = 0; i < count; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
    capacity = newCapacity;
}

public:
DynamicArray() {
capacity = 4;
count = 0;
data = new T[capacity];
}

~DynamicArray() {
    delete[] data;
}

DynamicArray(const DynamicArray& other) {
    capacity = other.capacity;
    count = other.count;
    data = new T[capacity];
    for (int i = 0; i < count; i++) {
        data[i] = other.data[i];
    }
}

DynamicArray& operator=(const DynamicArray& other) {
    if (this == &other) {
        return *this;
    }
    delete[] data;
    capacity = other.capacity;
    count = other.count;
    data = new T[capacity];
    for (int i = 0; i < count; i++) {
        data[i] = other.data[i];
    }
    return *this;
}

void pushBack(const T& item) {
    if (count == capacity) {
        grow();
    }
    data[count] = item;
    count++;
}

T& operator[](int index) {
    return data[index];
}

const T& operator[](int index) const {
    return data[index];
}

int size() const {
    return count;
}

void clear() {
    count = 0;
}

};