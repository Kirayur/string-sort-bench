#include "StringGenerator.h"
#include <algorithm>

static const std::string kAlphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "!@#%:;^&*()-.";

const std::string& StringGenerator::alphabet() {
    return kAlphabet;
}

StringGenerator::StringGenerator(std::uint64_t seed) : rng_(seed) {}

char StringGenerator::randomChar() {
    std::uniform_int_distribution<int> d(0, (int)kAlphabet.size() - 1);
    return kAlphabet[d(rng_)];
}

std::string StringGenerator::generateOne(int minLen, int maxLen) {
    std::uniform_int_distribution<int> dlen(minLen, maxLen);
    int len = dlen(rng_);
    std::string s;
    s.resize(len);
    for (int i = 0; i < len; ++i) s[i] = randomChar();
    return s;
}

std::vector<std::string> StringGenerator::generateRandom(int n, int minLen, int maxLen) {
    std::vector<std::string> a;
    a.reserve(n);
    for (int i = 0; i < n; ++i) a.push_back(generateOne(minLen, maxLen));
    return a;
}

std::vector<std::string> StringGenerator::generateReverseSorted(int n, int minLen, int maxLen) {
    std::vector<std::string> a = generateRandom(n, minLen, maxLen);
    std::sort(a.begin(), a.end(), std::greater<std::string>());
    return a;
}

std::vector<std::string> StringGenerator::generateAlmostSorted(int n, int swaps, int minLen, int maxLen) {
    std::vector<std::string> a = generateRandom(n, minLen, maxLen);
    std::sort(a.begin(), a.end());
    if (swaps < 0) swaps = std::max(1, n / 50);
    if (n >= 2) {
        std::uniform_int_distribution<int> di(0, n - 1);
        for (int k = 0; k < swaps; ++k) {
            int i = di(rng_), j = di(rng_);
            std::swap(a[i], a[j]);
        }
    }
    return a;
}

std::vector<std::string> StringGenerator::generateWithCommonPrefixes(int n, int prefixLen, int groupSize,
                                                                    int minLen, int maxLen) {
    std::vector<std::string> a;
    a.reserve(n);
    std::string prefix;
    prefix.resize(prefixLen);
    int inGroup = 0;
    for (int i = 0; i < n; ++i) {
        if (inGroup == 0) {
            for (int p = 0; p < prefixLen; ++p) prefix[p] = randomChar();
            inGroup = groupSize;
        }
        std::string tail = generateOne(std::max(1, minLen - prefixLen), std::max(1, maxLen - prefixLen));
        a.push_back(prefix + tail);
        --inGroup;
    }
    return a;
}
