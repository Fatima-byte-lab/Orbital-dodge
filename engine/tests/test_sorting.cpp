#include <iostream>
#include <cstdlib>
#include "sorting.h"

int main() {
    // Radix sort
    DynamicArray<int> none;
    radixSortIds(none);
    if (none.size() == 0) std::cout << "PASS: radix sort of an empty array" << std::endl;
    else std::cout << "FAIL: radix sort of an empty array" << std::endl;

    DynamicArray<int> one;
    one.pushBack(42);
    radixSortIds(one);
    if (one.size() == 1 && one[0] == 42) std::cout << "PASS: radix sort of one item" << std::endl;
    else std::cout << "FAIL: radix sort of one item" << std::endl;

    std::srand(11);
    DynamicArray<int> ids;
    for (int i = 0; i < 1000; i++) {
        ids.pushBack(std::rand() % 5000);
    }
    radixSortIds(ids);
    bool sorted = true;
    for (int i = 1; i < ids.size(); i++) {
        if (ids[i] < ids[i - 1]) sorted = false;
    }
    if (sorted && ids.size() == 1000) std::cout << "PASS: radix sort of 1000 random numbers" << std::endl;
    else std::cout << "FAIL: radix sort of 1000 random numbers" << std::endl;

    // Merge sort
    DynamicArray<Event> noEvents;
    mergeSortEvents(noEvents);
    if (noEvents.size() == 0) std::cout << "PASS: merge sort of an empty array" << std::endl;
    else std::cout << "FAIL: merge sort of an empty array" << std::endl;

    DynamicArray<Event> events;
    for (int i = 0; i < 1000; i++) {
        Event e;
        e.id = i;
        e.t = (double)(std::rand() % 20000);
        e.a = 1;
        e.b = 2;
        e.miss = 1;
        e.relSpeed = 1;
        e.risk = (double)(std::rand() % 100) / 100.0;
        e.level = 0;
        events.pushBack(e);
    }
    mergeSortEvents(events);
    bool eventsSorted = true;
    for (int i = 1; i < events.size(); i++) {
        if (eventComesFirst(events[i], events[i - 1])) eventsSorted = false;
    }
    if (eventsSorted && events.size() == 1000) std::cout << "PASS: merge sort of 1000 random events" << std::endl;
    else std::cout << "FAIL: merge sort of 1000 random events" << std::endl;

    return 0;
}
