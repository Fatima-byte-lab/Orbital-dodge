#include <iostream>
#include "linked_list.h"

int main() {
    LinkedList<int> list;
    if (list.size() == 0 && list.first() == 0) std::cout << "PASS: new list is empty" << std::endl;
    else std::cout << "FAIL: new list is empty" << std::endl;

    list.pushFront(1);
    list.pushFront(2);
    list.pushFront(3);
    if (list.size() == 3) std::cout << "PASS: size is 3" << std::endl;
    else std::cout << "FAIL: size is 3" << std::endl;

    // pushFront puts new items at the front: the order is 3, 2, 1
    ListNode<int>* cur = list.first();
    if (cur->value == 3 && cur->next->value == 2 && cur->next->next->value == 1 && cur->next->next->next == 0)
        std::cout << "PASS: order is 3, 2, 1" << std::endl;
    else std::cout << "FAIL: order is 3, 2, 1" << std::endl;

    LinkedList<int> copy = list;
    copy.pushFront(99);
    if (list.size() == 3 && copy.size() == 4) std::cout << "PASS: copy is separate from the original" << std::endl;
    else std::cout << "FAIL: copy is separate from the original" << std::endl;
    if (list.first()->value == 3 && copy.first()->value == 99) std::cout << "PASS: copy keeps its own values" << std::endl;
    else std::cout << "FAIL: copy keeps its own values" << std::endl;

    LinkedList<int> other;
    other.pushFront(7);
    other = list;
    if (other.size() == 3 && other.first()->value == 3) std::cout << "PASS: assignment copies the list" << std::endl;
    else std::cout << "FAIL: assignment copies the list" << std::endl;

    other = other;
    if (other.size() == 3) std::cout << "PASS: self-assignment is safe" << std::endl;
    else std::cout << "FAIL: self-assignment is safe" << std::endl;

    list.clear();
    if (list.size() == 0 && list.first() == 0) std::cout << "PASS: clear empties the list" << std::endl;
    else std::cout << "FAIL: clear empties the list" << std::endl;

    return 0;
}
