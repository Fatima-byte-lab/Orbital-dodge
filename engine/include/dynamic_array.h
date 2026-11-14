// Owner: Fatima
#pragma once

template <typename T>
class DynamicArray {
private:
T* data;
int count;
int capacity;

public:
DynamicArray() {
capacity = 4;
count = 0;
data = new T[capacity];
}
};