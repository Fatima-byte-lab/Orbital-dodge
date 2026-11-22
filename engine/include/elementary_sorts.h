// Owner: Areeba
// The slow, simple sorts. Used only as the baseline in the benchmark.
#pragma once
#include "types.h"
#include "dynamic_array.h"

void bubbleSort(DynamicArray<Event>& a);
void insertionSort(DynamicArray<Event>& a);
void selectionSort(DynamicArray<Event>& a);
