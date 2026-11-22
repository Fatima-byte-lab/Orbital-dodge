// Owner: Fatima
// Writes the result files that Unity reads. The formats are in section 3 of the document.
#pragma once
#include <string>
#include "types.h"
#include "dynamic_array.h"

bool writeObjectsCsv(const std::string& path, const DynamicArray<Object>& objects);
bool writePositionsCsv(const std::string& path, const DynamicArray<Sample>& samples);
bool writeEventsCsv(const std::string& path, const DynamicArray<Event>& events);
// levels[i] is the BFS level of object i (-1 = not reached).
bool writeBfsCsv(const std::string& path, int root, const DynamicArray<int>& levels);
bool writeManeuversCsv(const std::string& path, const DynamicArray<ManeuverRecord>& list);
bool writeSummaryJson(const std::string& path, int loaded, int skipped, int steps,
                      int candidates, int events, double seconds,
                      double windowHours, double stepSeconds, double cellSizeKm);
