#ifndef STRING_GENERATOR_H
#define STRING_GENERATOR_H

#include <string>
#include <vector>
#include <cstdint>
#include <random>

class StringGenerator {
public:
    static const int MIN_LEN = 10;
    static const int MAX_LEN = 200;
    static const int MAX_N = 3000;

    explicit StringGenerator(std::uint64_t seed = 42ULL);

    std::string generateOne(int minLen = MIN_LEN, int maxLen = MAX_LEN);

    std::vector<std::string> generateRandom(int n, int minLen = MIN_LEN, int maxLen = MAX_LEN);

    std::vector<std::string> generateReverseSorted(int n, int minLen = MIN_LEN, int maxLen = MAX_LEN);

    std::vector<std::string> generateAlmostSorted(int n, int swaps = -1, int minLen = MIN_LEN, int maxLen = MAX_LEN);

    std::vector<std::string> generateWithCommonPrefixes(int n, int prefixLen = 5, int groupSize = 20,
                                                        int minLen = MIN_LEN, int maxLen = MAX_LEN);

    static const std::string& alphabet();

private:
    std::mt19937_64 rng_;
    char randomChar();
};

#endif
