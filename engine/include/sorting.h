// Owner: Kiran
#pragma once
#include "types.h"
#include "dynamic_array.h"

// Sorts non-negative whole numbers, digit by digit.
void radixSortIds(DynamicArray<int>& a);

// Sorts events with the ranking rule (highest risk first).
void mergeSortEvents(DynamicArray<Event>& a);
