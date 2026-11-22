// Owner: Fatima
// Re-screening: compare the events of two runs.
#pragma once
#include <string>
#include "types.h"
#include "dynamic_array.h"

// Reads an events.csv file written by the engine.
bool loadEventsCsv(const std::string& path, DynamicArray<Event>& events);

// Matches events by their pair of objects, prints what changed and
// gives back the counts.
void compareRuns(const DynamicArray<Event>& oldEvents, const DynamicArray<Event>& newEvents,
                 int& added, int& gone, int& changed);
