#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include "benchmark.h"

int main() {
    runScreeningBenchmark("output/test_bench.csv");
    runSortingBenchmark("output/test_bench_sort.csv");

    std::ifstream in("output/test_bench.csv");
    std::string line;
    int lines = 0;
    bool samePairs = true;
    while (std::getline(in, line)) {
        lines++;
        if (lines > 1) {
            // columns: objects, brute_ms, hash_ms, pairs_brute, pairs_hash
            int c1 = line.find(',');
            int c2 = line.find(',', c1 + 1);
            int c3 = line.find(',', c2 + 1);
            int c4 = line.find(',', c3 + 1);
            std::string brute = line.substr(c3 + 1, c4 - c3 - 1);
            std::string hash = line.substr(c4 + 1);
            if (std::atoi(brute.c_str()) != std::atoi(hash.c_str())) samePairs = false;
        }
    }
    if (lines == 6) std::cout << "PASS: screening benchmark has 5 rows" << std::endl;
    else std::cout << "FAIL: screening benchmark has 5 rows: " << lines << std::endl;
    if (samePairs) std::cout << "PASS: brute force and hash find the same number of pairs in every row" << std::endl;
    else std::cout << "FAIL: brute force and hash find the same number of pairs in every row" << std::endl;

    std::ifstream in2("output/test_bench_sort.csv");
    int lines2 = 0;
    while (std::getline(in2, line)) {
        lines2++;
    }
    if (lines2 == 5) std::cout << "PASS: sorting benchmark has 4 rows" << std::endl;
    else std::cout << "FAIL: sorting benchmark has 4 rows: " << lines2 << std::endl;

    return 0;
}
