#include <iostream>
#include <string>
#include <vector>
#include <chrono>

static const int R = 256;
static long long g_cmp = 0;

int charAt(const std::string& s, int d) {
    g_cmp++;
    if (d >= (int)s.size()) return -1;
    return (unsigned char)s[d];
}

void msdSort(std::vector<std::string>& a, int L, int R_, int d,
             std::vector<std::string>& buf) {
    if (L >= R_) return;

    int count[R + 2] = {};

    for (int i = L; i <= R_; i++) {
        count[charAt(a[i], d) + 2]++;
    }
    for (int r = 0; r < R + 1; r++) {
        count[r + 1] += count[r];
    }

    int start[R + 2];
    for (int r = 0; r < R + 2; r++) {
        start[r] = count[r];
    }

    for (int i = L; i <= R_; i++) {
        buf[L + count[charAt(a[i], d) + 1]++] = std::move(a[i]);
    }
    for (int i = L; i <= R_; i++) {
        a[i] = std::move(buf[i]);
    }

    for (int r = 0; r < R; r++) {
        int lo = L + start[r + 1];
        int hi = L + start[r + 2] - 1;
        msdSort(a, lo, hi, d + 1, buf);
    }
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::cin.ignore();

    std::vector<std::string> a(n);
    for (int i = 0; i < n; i++) {
        std::getline(std::cin, a[i]);
    }

    auto t0 = std::chrono::high_resolution_clock::now();
    if (n > 0) {
        std::vector<std::string> buf(n);
        msdSort(a, 0, n - 1, 0, buf);
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double timeUs = std::chrono::duration<double, std::micro>(t1 - t0).count();

    for (const auto& s : a) {
        std::cout << s << "\n";
    }
    std::cerr << timeUs << " " << g_cmp << "\n";
    return 0;
}
