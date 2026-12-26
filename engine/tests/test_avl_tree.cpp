#include <iostream>
#include <cstdlib>
#include "avl_tree.h"

static Event makeEvent(int id, double t) {
    Event e;
    e.id = id;
    e.t = t;
    e.a = 1;
    e.b = 2;
    e.miss = 1;
    e.relSpeed = 1;
    e.risk = 0.5;
    e.level = 0;
    return e;
}

int main() {
    AvlTree empty;
    DynamicArray<Event> none;
    Event found;
    empty.rangeQuery(0, 100, none);
    if (none.size() == 0 && !empty.firstAfter(0, found) && empty.treeHeight() == 0) std::cout << "PASS: empty tree" << std::endl;
    else std::cout << "FAIL: empty tree" << std::endl;

    // Sorted input is the worst case for a normal BST. An AVL tree stays small.
    AvlTree tree;
    for (int i = 1; i <= 1000; i++) {
        tree.insert(makeEvent(i, (double)i));
    }
    if (tree.size() == 1000) std::cout << "PASS: 1000 events inserted" << std::endl;
    else std::cout << "FAIL: 1000 events inserted" << std::endl;
    if (tree.treeHeight() <= 12) std::cout << "PASS: height stays small (" << tree.treeHeight() << ")" << std::endl;
    else std::cout << "FAIL: height stays small: " << tree.treeHeight() << std::endl;

    DynamicArray<Event> range;
    tree.rangeQuery(100.0, 110.0, range);
    bool ordered = true;
    for (int i = 0; i < range.size(); i++) {
        if (range[i].t != 100.0 + i) ordered = false;
    }
    if (range.size() == 11 && ordered) std::cout << "PASS: range query 100 to 110 gives 11 events in order" << std::endl;
    else std::cout << "FAIL: range query 100 to 110 gives 11 events in order: " << range.size() << std::endl;

    DynamicArray<Event> outside;
    tree.rangeQuery(2000.0, 3000.0, outside);
    if (outside.size() == 0) std::cout << "PASS: range with no events" << std::endl;
    else std::cout << "FAIL: range with no events" << std::endl;

    if (tree.firstAfter(500.0, found) && found.t == 501.0) std::cout << "PASS: first event after 500 is 501" << std::endl;
    else std::cout << "FAIL: first event after 500 is 501" << std::endl;
    if (tree.firstAfter(0.5, found) && found.t == 1.0) std::cout << "PASS: first event after 0.5 is 1" << std::endl;
    else std::cout << "FAIL: first event after 0.5 is 1" << std::endl;
    if (!tree.firstAfter(1000.0, found)) std::cout << "PASS: no event after the last one" << std::endl;
    else std::cout << "FAIL: no event after the last one" << std::endl;

    // Random order: the range query must match a simple loop.
    std::srand(3);
    AvlTree tree2;
    DynamicArray<Event> all;
    for (int i = 0; i < 500; i++) {
        Event e = makeEvent(i, (double)(std::rand() % 10000));
        tree2.insert(e);
        all.pushBack(e);
    }
    DynamicArray<Event> fromTree;
    tree2.rangeQuery(2000.0, 4000.0, fromTree);
    int expected = 0;
    for (int i = 0; i < all.size(); i++) {
        if (all[i].t >= 2000.0 && all[i].t <= 4000.0) expected++;
    }
    bool sorted = true;
    for (int i = 1; i < fromTree.size(); i++) {
        if (fromTree[i].t < fromTree[i - 1].t) sorted = false;
    }
    if (fromTree.size() == expected && sorted) std::cout << "PASS: random order, range query matches a loop (" << expected << " events)" << std::endl;
    else std::cout << "FAIL: random order, range query matches a loop" << std::endl;
    if (tree2.treeHeight() <= 12) std::cout << "PASS: random order, height is small" << std::endl;
    else std::cout << "FAIL: random order, height is small" << std::endl;

    // Same time: ordered by id.
    AvlTree tree3;
    tree3.insert(makeEvent(5, 10.0));
    tree3.insert(makeEvent(2, 10.0));
    tree3.insert(makeEvent(9, 10.0));
    DynamicArray<Event> same;
    tree3.rangeQuery(10.0, 10.0, same);
    if (same.size() == 3 && same[0].id == 2 && same[1].id == 5 && same[2].id == 9) std::cout << "PASS: equal times are ordered by id" << std::endl;
    else std::cout << "FAIL: equal times are ordered by id" << std::endl;

    return 0;
}