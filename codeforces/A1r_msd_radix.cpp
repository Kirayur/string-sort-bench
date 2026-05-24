#include <iostream>
#include <vector>
#include <string>

static const int R = 256;

int charAt(const std::string& s, int d) {
    if (d < (int)s.size()) {
        return (unsigned char)s[d];
    }
    return -1;
}

void msdSort(std::vector<std::string>& a, std::vector<std::string>& aux, int lo, int hi, int d) {
    if (lo >= hi) return;
    std::vector<int> cnt(R + 2, 0);
    for (int i = lo; i <= hi; ++i) {
        ++cnt[charAt(a[i], d) + 2];
    }
    for (int r = 0; r < R + 1; ++r) {
        cnt[r + 1] += cnt[r];
    }
    for (int i = lo; i <= hi; ++i) {
        aux[cnt[charAt(a[i], d) + 1]] = a[i];
        ++cnt[charAt(a[i], d) + 1];
    }
    for (int i = lo; i <= hi; ++i) {
        a[i] = aux[i - lo];
    }
    for (int r = 0; r < R; ++r) {
        msdSort(a, aux, lo + cnt[r], lo + cnt[r + 1] - 1, d + 1);
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    if (n == 0) return 0;
    std::vector<std::string> a(n);
    for (int i = 0; i < n; ++i) std::cin >> a[i];
    std::vector<std::string> aux(n);
    msdSort(a, aux, 0, n - 1, 0);
    for (auto& s : a) std::cout << s << '\n';
    return 0;
}
