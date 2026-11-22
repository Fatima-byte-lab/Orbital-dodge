// Owner: Kiran
#include "benchmark.h"
#include "types.h"
#include "dynamic_array.h"
#include "screener.h"
#include "sorting.h"
#include "elementary_sorts.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>

// A random number between 0 and 1.
static double randomUnit() {
    return (double)std::rand() / (double)RAND_MAX;
}

void runScreeningBenchmark(const std::string& csvPath) {
    std::ofstream out(csvPath.c_str());
    out << "objects,brute_force_ms,spatial_hash_ms,pairs_brute,pairs_hash" << std::endl;

    int sizes[5] = {100, 500, 1000, 2000, 5000};
    std::srand(12345);

    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        DynamicArray<Vec3> pos;
        DynamicArray<int> valid;
        for (int i = 0; i < n; i++) {
            Vec3 p;
            p.x = (randomUnit() - 0.5) * 16000.0;
            p.y = (randomUnit() - 0.5) * 16000.0;
            p.z = (randomUnit() - 0.5) * 16000.0;
            pos.pushBack(p);
            valid.pushBack(1);
        }

        DynamicArray<Pair> brutePairs;
        std::clock_t start = std::clock();
        bruteForceStep(pos, valid, 300.0, 0, brutePairs);
        double bruteMs = 1000.0 * (double)(std::clock() - start) / CLOCKS_PER_SEC;

        DynamicArray<Pair> hashPairs;
        start = std::clock();
        screenStep(pos, valid, 300.0, 0, hashPairs);
        double hashMs = 1000.0 * (double)(std::clock() - start) / CLOCKS_PER_SEC;

        out << n << "," << bruteMs << "," << hashMs << ","
            << brutePairs.size() << "," << hashPairs.size() << std::endl;
        std::cout << "  " << n << " objects: brute force " << bruteMs << " ms, spatial hash "
                  << hashMs << " ms" << std::endl;
    }
}

static void fillRandomEvents(DynamicArray<Event>& a, int n) {
    a.clear();
    for (int i = 0; i < n; i++) {
        Event e;
        e.id = i;
        e.t = randomUnit() * 20000.0;
        e.a = 1;
        e.b = 2;
        e.miss = 1.0;
        e.relSpeed = 1.0;
        e.risk = randomUnit();
        e.level = 0;
        a.pushBack(e);
    }
}

void runSortingBenchmark(const std::string& csvPath) {
    std::ofstream out(csvPath.c_str());
    out << "events,merge_ms,bubble_ms,insertion_ms,selection_ms" << std::endl;

    int sizes[4] = {500, 1000, 2000, 4000};
    std::srand(777);

    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        DynamicArray<Event> original;
        fillRandomEvents(original, n);

        DynamicArray<Event> a = original;
        std::clock_t start = std::clock();
        mergeSortEvents(a);
        double mergeMs = 1000.0 * (double)(std::clock() - start) / CLOCKS_PER_SEC;

        a = original;
        start = std::clock();
        bubbleSort(a);
        double bubbleMs = 1000.0 * (double)(std::clock() - start) / CLOCKS_PER_SEC;

        a = original;
        start = std::clock();
        insertionSort(a);
        double insertionMs = 1000.0 * (double)(std::clock() - start) / CLOCKS_PER_SEC;

        a = original;
        start = std::clock();
        selectionSort(a);
        double selectionMs = 1000.0 * (double)(std::clock() - start) / CLOCKS_PER_SEC;

        out << n << "," << mergeMs << "," << bubbleMs << "," << insertionMs << ","
            << selectionMs << std::endl;
        std::cout << "  " << n << " events: merge " << mergeMs << " ms, bubble " << bubbleMs
                  << " ms, insertion " << insertionMs << " ms, selection " << selectionMs
                  << " ms" << std::endl;
    }
}
