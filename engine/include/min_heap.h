// Owner: Kiran
// MinHeap: a line at the hospital. The most important item is always at the front.
// The compare rule says which of two items comes first.
// The heap is stored in an array: the parent of position i is (i - 1) / 2,
// and its children are 2i + 1 and 2i + 2.
#pragma once
#include "dynamic_array.h"

template <typename T>
class MinHeap {
public:
    typedef bool (*CompareFunc)(const T&, const T&);

private:
    DynamicArray<T> items;   // may hold old items after the first 'used' places
    int used;                // how many places are really in the heap
    CompareFunc comesFirst;

    void swapItems(int i, int j) {
        T temp = items[i];
        items[i] = items[j];
        items[j] = temp;
    }

    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (comesFirst(items[i], items[parent])) {
                swapItems(i, parent);
                i = parent;
            } else {
                break;
            }
        }
    }

    void siftDown(int i) {
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int best = i;
            if (left < used && comesFirst(items[left], items[best])) {
                best = left;
            }
            if (right < used && comesFirst(items[right], items[best])) {
                best = right;
            }
            if (best == i) {
                break;
            }
            swapItems(i, best);
            i = best;
        }
    }

public:
    MinHeap(CompareFunc rule) {
        comesFirst = rule;
        used = 0;
    }

    void push(const T& item) {
        if (used == items.size()) {
            items.pushBack(item);
        } else {
            items[used] = item;
        }
        used++;
        siftUp(used - 1);
    }

    // Takes the front item out. Gives back false if the heap is empty.
    bool pop(T& out) {
        if (used == 0) {
            return false;
        }
        out = items[0];
        items[0] = items[used - 1];
        used--;
        if (used > 0) {
            siftDown(0);
        }
        return true;
    }

    bool top(T& out) const {
        if (used == 0) {
            return false;
        }
        out = items[0];
        return true;
    }

    bool isEmpty() const {
        return used == 0;
    }

    int size() const {
        return used;
    }
};
