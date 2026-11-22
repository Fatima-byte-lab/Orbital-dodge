// Owner: Areeba
#include "elementary_sorts.h"

void bubbleSort(DynamicArray<Event>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (eventComesFirst(a[j + 1], a[j])) {
                Event temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}

void insertionSort(DynamicArray<Event>& a) {
    int n = a.size();
    for (int i = 1; i < n; i++) {
        Event key = a[i];
        int j = i - 1;
        while (j >= 0 && eventComesFirst(key, a[j])) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

void selectionSort(DynamicArray<Event>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (eventComesFirst(a[j], a[best])) {
                best = j;
            }
        }
        if (best != i) {
            Event temp = a[i];
            a[i] = a[best];
            a[best] = temp;
        }
    }
}
