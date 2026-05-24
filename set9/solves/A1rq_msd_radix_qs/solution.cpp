#include <iostream>
#include <string>
#include <vector>
#include <chrono>

static const int R = 256;
static const int CUTOFF = 74;
static long long g_cmp = 0;

int charAt(const std::string& s, int d) {
    g_cmp++;
    if (d >= (int)s.size()) return -1;
    return (unsigned char)s[d];
}

void ternarySort(std::vector<std::string>& a, int L, int R_, int d) {
    if (L >= R_) return;
    int mid = L + (R_ - L) / 2;
    std::swap(a[L], a[mid]);
    int pivot = charAt(a[L], d);
    int lt = L, gt = R_;
    int i = L + 1;
    while (i <= gt) {
        int t = charAt(a[i], d);
        if (t < pivot) {
            std::swap(a[lt], a[i]);
            lt++;
            i++;
        } else if (t > pivot) {
            std::swap(a[i], a[gt]);
            gt--;
        } else {
            i++;
        }
    }
    ternarySort(a, L, lt - 1, d);
    if (pivot >= 0) ternarySort(a, lt, gt, d + 1);
    ternarySort(a, gt + 1, R_, d);
}

void msdSort(std::vector<std::string>& a, int L, int R_, int d,
             std::vector<std::string>& buf) {
    if (L >= R_) return;
    if (R_ - L + 1 < CUTOFF) {
        ternarySort(a, L, R_, d);
        return;
    }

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
