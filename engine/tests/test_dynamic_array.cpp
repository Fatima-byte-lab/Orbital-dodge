#include <iostream>
#include "dynamic_array.h"

int failures = 0;

void check(const char* name, bool ok) {
if (ok) {
std::cout << "PASS: " << name << std::endl;
} else {
std::cout << "FAIL: " << name << std::endl;
failures++;
}
}

int main() {
DynamicArray<int> a;
check("new array is empty", a.size() == 0);

for (int i = 0; i < 100; i++) {
    a.pushBack(i);
}
check("size is 100 after 100 pushes", a.size() == 100);
check("a[0] is 0", a[0] == 0);
check("a[4] is 4", a[4] == 4);
check("a[99] is 99", a[99] == 99);

DynamicArray<int> b = a;
b[0] = 999;
check("copy constructor: original is unchanged", a[0] == 0);
check("copy constructor: copy has the new value", b[0] == 999);

DynamicArray<int> c;
c.pushBack(7);
c = a;
c[1] = 555;
check("assignment: original is unchanged", a[1] == 1);
check("assignment: size is copied", c.size() == 100);

DynamicArray<int>& same = c;
c = same;
check("self-assignment keeps the data", c.size() == 100 && c[1] == 555);

DynamicArray<int> one;
one.pushBack(42);
check("array with one item", one.size() == 1 && one[0] == 42);

a.clear();
check("clear makes size 0", a.size() == 0);

if (failures == 0) {
    std::cout << "ALL TESTS PASSED" << std::endl;
}
return failures;

}