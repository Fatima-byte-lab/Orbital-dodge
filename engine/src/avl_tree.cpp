// Owner: Kiran
// Owner: Kiran
#include "avl_tree.h"

AvlTree::AvlTree() {
    root = 0;
    count = 0;
}

AvlTree::~AvlTree() {
    destroy(root);
}

void AvlTree::destroy(AvlNode* n) {
    if (n == 0) {
        return;
    }
    destroy(n->left);
    destroy(n->right);
    delete n;
}

int AvlTree::heightOf(AvlNode* n) const {
    if (n == 0) return 0;
    return n->height;
}

// left height minus right height
int AvlTree::balanceOf(AvlNode* n) const {
    if (n == 0) return 0;
    return heightOf(n->left) - heightOf(n->right);
}

void AvlTree::updateHeight(AvlNode* n) {
    int hl = heightOf(n->left);
    int hr = heightOf(n->right);
    if (hl > hr) {
        n->height = hl + 1;
    } else {
        n->height = hr + 1;
    }
}

AvlNode* AvlTree::rotateRight(AvlNode* y) {
    AvlNode* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AvlNode* AvlTree::rotateLeft(AvlNode* x) {
    AvlNode* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

// Order by time. If the time is the same, order by id.
bool AvlTree::isBefore(const Event& a, const Event& b) const {
    if (a.t < b.t) return true;
    if (a.t > b.t) return false;
    return a.id < b.id;
}

AvlNode* AvlTree::insertNode(AvlNode* n, const Event& e) {
    if (n == 0) {
        AvlNode* fresh = new AvlNode;
        fresh->ev = e;
        fresh->height = 1;
        fresh->left = 0;
        fresh->right = 0;
        return fresh;
    }

    if (isBefore(e, n->ev)) {
        n->left = insertNode(n->left, e);
    } else {
        n->right = insertNode(n->right, e);
    }

    updateHeight(n);
    int balance = balanceOf(n);

    // Left-left case
    if (balance > 1 && balanceOf(n->left) >= 0) {
        return rotateRight(n);
    }
    // Left-right case
    if (balance > 1 && balanceOf(n->left) < 0) {
        n->left = rotateLeft(n->left);
        return rotateRight(n);
    }
    // Right-right case
    if (balance < -1 && balanceOf(n->right) <= 0) {
        return rotateLeft(n);
    }
    // Right-left case
    if (balance < -1 && balanceOf(n->right) > 0) {
        n->right = rotateRight(n->right);
        return rotateLeft(n);
    }
    return n;
}

void AvlTree::insert(const Event& e) {
    root = insertNode(root, e);
    count++;
}

void AvlTree::collect(AvlNode* n, double t1, double t2, DynamicArray<Event>& out) const {
    if (n == 0) {
        return;
    }
    if (n->ev.t >= t1) {
        collect(n->left, t1, t2, out);     // left branch may have times inside
    }
    if (n->ev.t >= t1 && n->ev.t <= t2) {
        out.pushBack(n->ev);
    }
    if (n->ev.t <= t2) {
        collect(n->right, t1, t2, out);    // right branch may have times inside
    }
}

void AvlTree::rangeQuery(double t1, double t2, DynamicArray<Event>& out) const {
    collect(root, t1, t2, out);
}

bool AvlTree::firstAfter(double t, Event& out) const {
    bool found = false;
    AvlNode* cur = root;
    while (cur != 0) {
        if (cur->ev.t > t) {
            out = cur->ev;
            found = true;
            cur = cur->left;
        } else {
            cur = cur->right;
        }
    }
    return found;
}

int AvlTree::treeHeight() const {
    return heightOf(root);
}

int AvlTree::size() const {
    return count;
}
