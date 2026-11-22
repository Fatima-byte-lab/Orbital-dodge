#include <iostream>
#include <cstdlib>
#include "elementary_sorts.h"
#include "sorting.h"

static void fill(DynamicArray<Event>& a, int n) {
    a.clear();
    for (int i = 0; i < n; i++) {
        Event e;
        e.id = i;
        e.t = (double)(std::rand() % 20000);
        e.a = 1;
        e.b = 2;
        e.miss = 1;
        e.relSpeed = 1;
        e.risk = (double)(std::rand() % 50) / 100.0;
        e.level = 0;
        a.pushBack(e);
    }
}

static bool isSorted(const DynamicArray<Event>& a) {
    for (int i = 1; i < a.size(); i++) {
        if (eventComesFirst(a[i], a[i - 1])) return false;
    }
    return true;
}

int main() {
    std::srand(21);
    DynamicArray<Event> original;
    fill(original, 200);

    DynamicArray<Event> reference = original;
    mergeSortEvents(reference);

    DynamicArray<Event> a = original;
    bubbleSort(a);
    if (isSorted(a) && a.size() == 200) std::cout << "PASS: bubble sort" << std::endl;
    else std::cout << "FAIL: bubble sort" << std::endl;

    a = original;
    insertionSort(a);
    if (isSorted(a) && a.size() == 200) std::cout << "PASS: insertion sort" << std::endl;
    else std::cout << "FAIL: insertion sort" << std::endl;

    a = original;
    selectionSort(a);
    if (isSorted(a) && a.size() == 200) std::cout << "PASS: selection sort" << std::endl;
    else std::cout << "FAIL: selection sort" << std::endl;

    // The result must be the same as the merge sort.
    bool same = true;
    for (int i = 0; i < 200; i++) {
        if (a[i].id != reference[i].id) same = false;
    }
    if (same) std::cout << "PASS: selection sort gives the same order as merge sort" << std::endl;
    else std::cout << "FAIL: selection sort gives the same order as merge sort" << std::endl;

    DynamicArray<Event> empty;
    bubbleSort(empty);
    insertionSort(empty);
    selectionSort(empty);
    DynamicArray<Event> single;
    fill(single, 1);
    bubbleSort(single);
    insertionSort(single);
    selectionSort(single);
    if (empty.size() == 0 && single.size() == 1) std::cout << "PASS: empty array and one item" << std::endl;
    else std::cout << "FAIL: empty array and one item" << std::endl;

    return 0;
}
