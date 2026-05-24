#ifndef STRING_SORT_TESTER_H
#define STRING_SORT_TESTER_H

#include <string>
#include <vector>
#include <cstdint>

struct SortResult {
    double timeMicros;
    std::uint64_t charCmp;
};

class StringSortTester {
public:
    static const int R = 256;
    static const int MSD_CUTOFF = 74;

    explicit StringSortTester(int repeats = 5);

    SortResult testStdQuickSort (const std::vector<std::string>& data);
    SortResult testStdMergeSort (const std::vector<std::string>& data);
    SortResult testStringQuick3 (const std::vector<std::string>& data);
    SortResult testStringMerge  (const std::vector<std::string>& data);
    SortResult testMsdRadix     (const std::vector<std::string>& data);
    SortResult testMsdRadixQuick(const std::vector<std::string>& data);

private:
    int repeats_;
    template <typename F>
    SortResult runTimed(F fn, const std::vector<std::string>& data);
};

#endif
