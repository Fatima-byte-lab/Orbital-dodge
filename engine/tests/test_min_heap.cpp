#include <iostream>
#include <cstdlib>
#include "min_heap.h"
#include "types.h"

static Event makeEvent(int id, double t, double risk) {
    Event e;
    e.id = id;
    e.t = t;
    e.a = 1;
    e.b = 2;
    e.miss = 1;
    e.relSpeed = 1;
    e.risk = risk;
    e.level = 0;
    return e;
}

int main() {
    MinHeap<Event> heap(eventComesFirst);

    Event out;
    if (heap.isEmpty() && !heap.pop(out) && !heap.top(out)) std::cout << "PASS: empty heap gives false" << std::endl;
    else std::cout << "FAIL: empty heap gives false" << std::endl;

    std::srand(5);
    for (int i = 0; i < 20; i++) {
        heap.push(makeEvent(i, (double)i, (double)(std::rand() % 1000) / 1000.0));
    }
    if (heap.size() == 20) std::cout << "PASS: 20 events pushed" << std::endl;
    else std::cout << "FAIL: 20 events pushed" << std::endl;

    Event first;
    heap.top(first);

    bool inOrder = true;
    double lastRisk = 2.0;
    int count = 0;
    while (heap.pop(out)) {
        if (out.risk > lastRisk) inOrder = false;
        lastRisk = out.risk;
        count++;
    }
    if (inOrder && count == 20) std::cout << "PASS: events come out with the highest risk first" << std::endl;
    else std::cout << "FAIL: events come out with the highest risk first" << std::endl;
    if (heap.isEmpty()) std::cout << "PASS: heap is empty at the end" << std::endl;
    else std::cout << "FAIL: heap is empty at the end" << std::endl;

    // Same risk: the earlier time comes first.
    heap.push(makeEvent(1, 500.0, 0.5));
    heap.push(makeEvent(2, 100.0, 0.5));
    heap.push(makeEvent(3, 300.0, 0.5));
    heap.pop(out);
    if (out.id == 2) std::cout << "PASS: equal risk, earlier time first" << std::endl;
    else std::cout << "FAIL: equal risk, earlier time first" << std::endl;
    heap.pop(out);
    heap.pop(out);

    // The heap can be used again after it was emptied.
    heap.push(makeEvent(9, 1.0, 0.1));
    heap.push(makeEvent(8, 1.0, 0.9));
    heap.top(out);
    if (out.id == 8 && heap.size() == 2) std::cout << "PASS: heap works again after it was emptied" << std::endl;
    else std::cout << "FAIL: heap works again after it was emptied" << std::endl;

    return 0;
}
