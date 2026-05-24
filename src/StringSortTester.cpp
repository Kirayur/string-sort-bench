#include "StringSortTester.h"

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <functional>

static std::uint64_t g_charCmp = 0;

static int strCmpCounting(const std::string& a, const std::string& b) {
    int n = (int)std::min(a.size(), b.size());
    for (int i = 0; i < n; ++i) {
        ++g_charCmp;
        if ((unsigned char)a[i] != (unsigned char)b[i]) {
            return (unsigned char)a[i] < (unsigned char)b[i] ? -1 : 1;
        }
    }
    if (a.size() == b.size()) return 0;
    return a.size() < b.size() ? -1 : 1;
}

static void stdQuickSortRec(std::vector<std::string>& a, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    if (strCmpCounting(a[mid], a[lo]) < 0) std::swap(a[mid], a[lo]);
    if (strCmpCounting(a[hi], a[lo]) < 0) std::swap(a[hi],  a[lo]);
    if (strCmpCounting(a[hi], a[mid]) < 0) std::swap(a[hi], a[mid]);
    std::string pivot = a[mid];
    std::swap(a[mid], a[hi - 1 < lo ? hi : hi - 1]);
    int i = lo - 1, j = hi + 1;
    while (true) {
        do { ++i; } while (strCmpCounting(a[i], pivot) < 0);
        do { --j; } while (strCmpCounting(a[j], pivot) > 0);
        if (i >= j) break;
        std::swap(a[i], a[j]);
    }
    stdQuickSortRec(a, lo, j);
    stdQuickSortRec(a, j + 1, hi);
}

static void stdMergeRec(std::vector<std::string>& a, std::vector<std::string>& buf, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    stdMergeRec(a, buf, lo, mid);
    stdMergeRec(a, buf, mid + 1, hi);
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (strCmpCounting(a[i], a[j]) <= 0) {
            buf[k++] = a[i++];
        } else {
            buf[k++] = a[j++];
        }
    }
    while (i <= mid) buf[k++] = a[i++];
    while (j <= hi)  buf[k++] = a[j++];
    for (int t = lo; t <= hi; ++t) a[t] = buf[t];
}

static int charAtCnt(const std::string& s, int d) {
    if (d < (int)s.size()) {
        return (unsigned char)s[d];
    }
    return -1;
}

static void string3Way(std::vector<std::string>& a, int lo, int hi, int d) {
    if (lo >= hi) return;
    int v = charAtCnt(a[lo], d);
    int lt = lo, gt = hi, i = lo + 1;
    while (i <= gt) {
        ++g_charCmp;
        int c = charAtCnt(a[i], d);
        if (c < v)      { std::swap(a[lt], a[i]); ++lt; ++i; }
        else if (c > v) { std::swap(a[i],  a[gt]); --gt; }
        else ++i;
    }
    string3Way(a, lo, lt - 1, d);
    if (v >= 0) string3Way(a, lt, gt, d + 1);
    string3Way(a, gt + 1, hi, d);
}

static std::vector<std::string> g_buf;
static std::vector<int> g_lcp, g_lcpBuf;

static int calcLcpCnt(const std::string& a, const std::string& b, int k) {
    int n = (int)std::min(a.size(), b.size());
    while (k < n) {
        ++g_charCmp;
        if (a[k] != b[k]) break;
        ++k;
    }
    return k;
}

static int cmpAtCnt(const std::string& a, const std::string& b, int pos) {
    bool aEnd = pos >= (int)a.size();
    bool bEnd = pos >= (int)b.size();
    if (aEnd && bEnd) return 0;
    if (aEnd) return -1;
    if (bEnd) return 1;
    ++g_charCmp;
    return ((unsigned char)a[pos] < (unsigned char)b[pos]) ? -1 : 1;
}

static void doMergeLcp(std::vector<std::string>& a, int lo, int mid, int hi) {
    for (int k = lo; k <= hi; ++k) { g_buf[k] = a[k]; g_lcpBuf[k] = g_lcp[k]; }
    int i = lo, j = mid + 1, k = lo;
    int h = calcLcpCnt(g_buf[i], g_buf[j], 0);
    int cmp = cmpAtCnt(g_buf[i], g_buf[j], h);
    int ps;
    if (cmp <= 0) { a[k++] = g_buf[i++]; ps = 0; }
    else          { a[k++] = g_buf[j++]; ps = 1; }
    while (i <= mid && j <= hi) {
        int nh;
        if (ps == 0) {
            int l = (i > lo) ? g_lcpBuf[i] : 0;
            if      (l > h) { cmp = -1; nh = h; }
            else if (l < h) { cmp =  1; nh = l; }
            else { nh = calcLcpCnt(g_buf[i], g_buf[j], h); cmp = cmpAtCnt(g_buf[i], g_buf[j], nh); }
        } else {
            int l = (j > mid + 1) ? g_lcpBuf[j] : 0;
            if      (l > h) { cmp =  1; nh = h; }
            else if (l < h) { cmp = -1; nh = l; }
            else { nh = calcLcpCnt(g_buf[i], g_buf[j], h); cmp = cmpAtCnt(g_buf[i], g_buf[j], nh); }
        }
        h = nh;
        if (cmp <= 0) { a[k++] = g_buf[i++]; ps = 0; }
        else          { a[k++] = g_buf[j++]; ps = 1; }
    }
    while (i <= mid) a[k++] = g_buf[i++];
    while (j <= hi)  a[k++] = g_buf[j++];
    for (int m = lo + 1; m <= hi; ++m)
        g_lcp[m] = calcLcpCnt(a[m - 1], a[m], 0);
}

static void stringMergeRec(std::vector<std::string>& a, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    stringMergeRec(a, lo, mid);
    stringMergeRec(a, mid + 1, hi);
    doMergeLcp(a, lo, mid, hi);
}

static int msdCharAt(const std::string& s, int d) {
    if (d < (int)s.size()) {
        ++g_charCmp;
        return (unsigned char)s[d];
    }
    return -1;
}

static void msdSortRec(std::vector<std::string>& a, std::vector<std::string>& aux,
                       int lo, int hi, int d, int R) {
    if (lo >= hi) return;
    std::vector<int> cnt(R + 2, 0);
    for (int i = lo; i <= hi; ++i) ++cnt[msdCharAt(a[i], d) + 2];
    for (int r = 0; r < R + 1; ++r) cnt[r + 1] += cnt[r];
    for (int i = lo; i <= hi; ++i) {
        int c = msdCharAt(a[i], d) + 1;
        aux[cnt[c]++] = a[i];
    }
    for (int i = lo; i <= hi; ++i) a[i] = aux[i - lo];
    for (int r = 0; r < R; ++r)
        msdSortRec(a, aux, lo + cnt[r], lo + cnt[r + 1] - 1, d + 1, R);
}

static void msdSortRecQuick(std::vector<std::string>& a, std::vector<std::string>& aux,
                            int lo, int hi, int d, int R, int cutoff) {
    if (lo >= hi) return;
    if (hi - lo + 1 < cutoff) {
        string3Way(a, lo, hi, d);
        return;
    }
    std::vector<int> cnt(R + 2, 0);
    for (int i = lo; i <= hi; ++i) ++cnt[msdCharAt(a[i], d) + 2];
    for (int r = 0; r < R + 1; ++r) cnt[r + 1] += cnt[r];
    for (int i = lo; i <= hi; ++i) {
        int c = msdCharAt(a[i], d) + 1;
        aux[cnt[c]++] = a[i];
    }
    for (int i = lo; i <= hi; ++i) a[i] = aux[i - lo];
    for (int r = 0; r < R; ++r)
        msdSortRecQuick(a, aux, lo + cnt[r], lo + cnt[r + 1] - 1, d + 1, R, cutoff);
}

StringSortTester::StringSortTester(int repeats) : repeats_(repeats) {}

template <typename F>
SortResult StringSortTester::runTimed(F fn, const std::vector<std::string>& data) {
    SortResult res{};
    {
        std::vector<std::string> a = data;
        g_charCmp = 0;
        fn(a);
        res.charCmp = g_charCmp;
    }
    double total = 0.0;
    for (int r = 0; r < repeats_; ++r) {
        std::vector<std::string> a = data;
        g_charCmp = 0;
        auto t0 = std::chrono::high_resolution_clock::now();
        fn(a);
        auto t1 = std::chrono::high_resolution_clock::now();
        total += std::chrono::duration<double, std::micro>(t1 - t0).count();
    }
    res.timeMicros = total / std::max(1, repeats_);
    return res;
}

SortResult StringSortTester::testStdQuickSort(const std::vector<std::string>& data) {
    return runTimed([](std::vector<std::string>& a){
        if (!a.empty()) stdQuickSortRec(a, 0, (int)a.size() - 1);
    }, data);
}

SortResult StringSortTester::testStdMergeSort(const std::vector<std::string>& data) {
    return runTimed([](std::vector<std::string>& a){
        if (a.empty()) return;
        std::vector<std::string> buf(a.size());
        stdMergeRec(a, buf, 0, (int)a.size() - 1);
    }, data);
}

SortResult StringSortTester::testStringQuick3(const std::vector<std::string>& data) {
    return runTimed([](std::vector<std::string>& a){
        if (!a.empty()) string3Way(a, 0, (int)a.size() - 1, 0);
    }, data);
}

SortResult StringSortTester::testStringMerge(const std::vector<std::string>& data) {
    return runTimed([](std::vector<std::string>& a){
        if (a.empty()) return;
        g_buf.assign(a.size(), std::string());
        g_lcp.assign(a.size(), 0);
        g_lcpBuf.assign(a.size(), 0);
        stringMergeRec(a, 0, (int)a.size() - 1);
    }, data);
}

SortResult StringSortTester::testMsdRadix(const std::vector<std::string>& data) {
    return runTimed([](std::vector<std::string>& a){
        if (a.empty()) return;
        std::vector<std::string> aux(a.size());
        msdSortRec(a, aux, 0, (int)a.size() - 1, 0, R);
    }, data);
}

SortResult StringSortTester::testMsdRadixQuick(const std::vector<std::string>& data) {
    return runTimed([](std::vector<std::string>& a){
        if (a.empty()) return;
        std::vector<std::string> aux(a.size());
        msdSortRecQuick(a, aux, 0, (int)a.size() - 1, 0, R, MSD_CUTOFF);
    }, data);
}
