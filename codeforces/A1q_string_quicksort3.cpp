#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

int charAt(const std::string& s, int d) {
    if (d < (int)s.size()) {
        return (unsigned char)s[d];
    }
    return -1;
}

void sort3way(std::vector<std::string>& a, int lo, int hi, int d) {
    if (lo >= hi) return;
    int v = charAt(a[lo], d);
    int lt = lo, gt = hi, i = lo + 1;
    while (i <= gt) {
        int c = charAt(a[i], d);
        if (c < v) { std::swap(a[lt], a[i]); ++lt; ++i; }
        else if (c > v) { std::swap(a[i], a[gt]); --gt; }
        else ++i;
    }
    sort3way(a, lo, lt - 1, d);
    if (v >= 0) sort3way(a, lt, gt, d + 1);
    sort3way(a, gt + 1, hi, d);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    if (n == 0) return 0;
    std::vector<std::string> a(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i];
    sort3way(a, 0, n - 1, 0);
    for (auto& s : a) std::cout << s << '\n';
    return 0;
}
