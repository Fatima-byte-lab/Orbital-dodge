// Owner: Kiran
// Times the slow way against the fast way, and writes the results to CSV files.
#pragma once
#include <string>

// Brute force against the spatial hash for 100, 500, 1000, 2000 and 5000 objects.
void runScreeningBenchmark(const std::string& csvPath);

// Merge sort against bubble, insertion and selection sort.
void runSortingBenchmark(const std::string& csvPath);
