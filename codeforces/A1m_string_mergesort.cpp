#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

std::vector<std::string> buf;
std::vector<int> lcp, lcpBuf;

int calcLcp(const std::string& a, const std::string& b, int k) {
    int n = std::min((int)a.size(), (int)b.size());
    while (k < n && a[k] == b[k]) ++k;
    return k;
}

int cmpAt(const std::string& a, const std::string& b, int pos) {
    if (pos >= (int)a.size() && pos >= (int)b.size()) return 0;
    if (pos >= (int)a.size()) return -1;
    if (pos >= (int)b.size()) return 1;
    return ((unsigned char)a[pos] < (unsigned char)b[pos]) ? -1 : 1;
}

void doMerge(std::vector<std::string>& a, int lo, int mid, int hi) {
    for (int k = lo; k <= hi; ++k) {
        buf[k] = a[k];
        lcpBuf[k] = lcp[k];
    }
    int i = lo, j = mid + 1, k = lo;
    int h = calcLcp(buf[i], buf[j], 0);
    int cmp = cmpAt(buf[i], buf[j], h);
    int ps;
    if (cmp <= 0) { a[k] = buf[i]; ++k; ++i; ps = 0; }
    else { a[k] = buf[j]; ++k; ++j; ps = 1; }
    while (i <= mid && j <= hi) {
        int nh;
        if (ps == 0) {
            int l = (i > lo) ? lcpBuf[i] : 0;
            if (l > h) { cmp = -1; nh = h; }
            else if (l < h) { cmp = 1; nh = l; }
            else { nh = calcLcp(buf[i], buf[j], h); cmp = cmpAt(buf[i], buf[j], nh); }
        } else {
            int l = (j > mid + 1) ? lcpBuf[j] : 0;
            if (l > h) { cmp = 1; nh = h; }
            else if (l < h) { cmp = -1; nh = l; }
            else { nh = calcLcp(buf[i], buf[j], h); cmp = cmpAt(buf[i], buf[j], nh); }
        }
        h = nh;
        if (cmp <= 0) { a[k] = buf[i]; ++k; ++i; ps = 0; }
        else { a[k] = buf[j]; ++k; ++j; ps = 1; }
    }
    while (i <= mid) { a[k] = buf[i]; ++k; ++i; }
    while (j <= hi) { a[k] = buf[j]; ++k; ++j; }
    for (int m = lo + 1; m <= hi; ++m)
        lcp[m] = calcLcp(a[m - 1], a[m], 0);
}

void msort(std::vector<std::string>& a, int lo, int hi) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    msort(a, lo, mid);
    msort(a, mid + 1, hi);
    doMerge(a, lo, mid, hi);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    if (n == 0) return 0;
    std::vector<std::string> a(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i];
    buf.resize(n);
    lcp.assign(n, 0);
    lcpBuf.resize(n, 0);
    msort(a, 0, n - 1);
    for (auto& s : a) std::cout << s << '\n';
    return 0;
}
