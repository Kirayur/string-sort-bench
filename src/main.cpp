#include "StringGenerator.h"
#include "StringSortTester.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

struct Algo {
    const char* name;
    SortResult (StringSortTester::*fn)(const std::vector<std::string>&);
};

int main(int argc, char** argv) {
    int step = 100;
    int maxN = StringGenerator::MAX_N;
    int repeats = 3;
    std::string outPath = "results.csv";

    for (int i = 1; i < argc; ++i) {
        std::string s = argv[i];
        if (s == "--step" && i + 1 < argc)    step = std::stoi(argv[++i]);
        else if (s == "--max" && i + 1 < argc) maxN = std::stoi(argv[++i]);
        else if (s == "--repeats" && i + 1 < argc) repeats = std::stoi(argv[++i]);
        else if (s == "--out" && i + 1 < argc) outPath = argv[++i];
    }

    StringGenerator gen(123456789ULL);
    std::vector<std::string> poolRandom = gen.generateRandom(maxN);
    std::vector<std::string> poolReverse = gen.generateReverseSorted(maxN);
    std::vector<std::string> poolAlmost = gen.generateAlmostSorted(maxN);
    std::vector<std::string> poolPrefix = gen.generateWithCommonPrefixes(maxN, 8, 25);

    struct DataSet { const char* name; const std::vector<std::string>* pool; };
    std::vector<DataSet> sets = {
        {"random",          &poolRandom},
        {"reverse_sorted",  &poolReverse},
        {"almost_sorted",   &poolAlmost},
        {"common_prefixes", &poolPrefix},
    };

    StringSortTester tester(repeats);
    std::vector<Algo> algos = {
        {"std_quicksort", &StringSortTester::testStdQuickSort},
        {"std_mergesort", &StringSortTester::testStdMergeSort},
        {"string_quicksort3", &StringSortTester::testStringQuick3},
        {"string_mergesort", &StringSortTester::testStringMerge},
        {"msd_radix", &StringSortTester::testMsdRadix},
        {"msd_radix_quick", &StringSortTester::testMsdRadixQuick},
    };

    std::ofstream out(outPath);
    out << "dataset,n,algorithm,time_us,char_cmp\n";

    for (int n = step; n <= maxN; n += step) {
        std::cout << "n = " << n << std::endl;
        for (const auto& ds : sets) {
            std::vector<std::string> sample(ds.pool->begin(), ds.pool->begin() + n);
            for (const auto& alg : algos) {
                SortResult r = (tester.*(alg.fn))(sample);
                out << ds.name << ',' << n << ',' << alg.name << ','
                    << r.timeMicros << ',' << r.charCmp << '\n';
            }
        }
        out.flush();
    }

    std::cout << "written to " << outPath << "\n";
    return 0;
}
