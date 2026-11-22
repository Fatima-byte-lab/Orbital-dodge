// Owner: Kiran
#include "sorting.h"

void radixSortIds(DynamicArray<int>& a) {
    int n = a.size();
    if (n < 2) {
        return;
    }

    int biggest = a[0];
    for (int i = 1; i < n; i++) {
        if (a[i] > biggest) biggest = a[i];
    }

    DynamicArray<int> output;
    for (int i = 0; i < n; i++) {
        output.pushBack(0);
    }

    // One round for each digit: ones, tens, hundreds ...
    for (int place = 1; biggest / place > 0; place = place * 10) {
        int counts[10];
        for (int d = 0; d < 10; d++) counts[d] = 0;

        for (int i = 0; i < n; i++) {
            int digit = (a[i] / place) % 10;
            counts[digit]++;
        }
        for (int d = 1; d < 10; d++) {
            counts[d] = counts[d] + counts[d - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            int digit = (a[i] / place) % 10;
            counts[digit]--;
            output[counts[digit]] = a[i];
        }
        for (int i = 0; i < n; i++) {
            a[i] = output[i];
        }
    }
}

static void mergeRange(DynamicArray<Event>& a, DynamicArray<Event>& temp, int lo, int mid, int hi) {
    int i = lo;
    int j = mid + 1;
    int k = lo;
    while (i <= mid && j <= hi) {
        if (eventComesFirst(a[j], a[i])) {
            temp[k] = a[j];
            j++;
        } else {
            temp[k] = a[i];
            i++;
        }
        k++;
    }
    while (i <= mid) {
        temp[k] = a[i];
        i++;
        k++;
    }
    while (j <= hi) {
        temp[k] = a[j];
        j++;
        k++;
    }
    for (int x = lo; x <= hi; x++) {
        a[x] = temp[x];
    }
}

static void sortRange(DynamicArray<Event>& a, DynamicArray<Event>& temp, int lo, int hi) {
    if (lo >= hi) {
        return;
    }
    int mid = (lo + hi) / 2;
    sortRange(a, temp, lo, mid);
    sortRange(a, temp, mid + 1, hi);
    mergeRange(a, temp, lo, mid, hi);
}

void mergeSortEvents(DynamicArray<Event>& a) {
    int n = a.size();
    if (n < 2) {
        return;
    }
    DynamicArray<Event> temp;
    for (int i = 0; i < n; i++) {
        temp.pushBack(a[0]);
    }
    sortRange(a, temp, 0, n - 1);
}
