// Owner: Kiran
// AvlTree: a library shelf that always stays balanced.
// Events are kept in order of time, so we can ask: what happens between t1 and t2?
#pragma once
#include "types.h"
#include "dynamic_array.h"

struct AvlNode {
    Event ev;
    int height;
    AvlNode* left;
    AvlNode* right;
};

class AvlTree {
private:
    AvlNode* root;
    int count;

    AvlTree(const AvlTree&);
    AvlTree& operator=(const AvlTree&);

    int heightOf(AvlNode* n) const;
    int balanceOf(AvlNode* n) const;
    void updateHeight(AvlNode* n);
    AvlNode* rotateRight(AvlNode* y);
    AvlNode* rotateLeft(AvlNode* x);
    bool isBefore(const Event& a, const Event& b) const;
    AvlNode* insertNode(AvlNode* n, const Event& e);
    void collect(AvlNode* n, double t1, double t2, DynamicArray<Event>& out) const;
    void destroy(AvlNode* n);

public:
    AvlTree();
    ~AvlTree();

    void insert(const Event& e);
    // Adds to 'out' every event with t1 <= time <= t2, in order of time.
    void rangeQuery(double t1, double t2, DynamicArray<Event>& out) const;
    // The first event with a time bigger than t. False if there is none.
    bool firstAfter(double t, Event& out) const;
    int treeHeight() const;
    int size() const;
};
