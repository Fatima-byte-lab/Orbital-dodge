// Owner: Sehrish
// A chain of train carts. Each cart holds one value and knows the next cart.
#pragma once

template <typename T>
struct ListNode {
    T value;
    ListNode<T>* next;
};

template <typename T>
class LinkedList {
private:
    ListNode<T>* head;
    int count;

    void copyFrom(const LinkedList& other) {
        ListNode<T>* tail = 0;
        ListNode<T>* cur = other.head;
        while (cur != 0) {
            ListNode<T>* n = new ListNode<T>;
            n->value = cur->value;
            n->next = 0;
            if (tail == 0) {
                head = n;
            } else {
                tail->next = n;
            }
            tail = n;
            count++;
            cur = cur->next;
        }
    }

public:
    LinkedList() {
        head = 0;
        count = 0;
    }

    ~LinkedList() {
        clear();
    }

    LinkedList(const LinkedList& other) {
        head = 0;
        count = 0;
        copyFrom(other);
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this == &other) {
            return *this;
        }
        clear();
        copyFrom(other);
        return *this;
    }

    void pushFront(const T& value) {
        ListNode<T>* n = new ListNode<T>;
        n->value = value;
        n->next = head;
        head = n;
        count++;
    }

    int size() const {
        return count;
    }

    ListNode<T>* first() const {
        return head;
    }

    void clear() {
        while (head != 0) {
            ListNode<T>* next = head->next;
            delete head;
            head = next;
        }
        count = 0;
    }
};
