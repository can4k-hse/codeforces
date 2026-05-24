#include <iostream>
#include <string>
#include <vector>
#include <chrono>

static long long g_cmp = 0;

int charAt(const std::string& s, int d) {
    g_cmp++;
    if (d >= (int)s.size()) return -1;
    return (unsigned char)s[d];
}

void sortRec(std::vector<std::string>& a, int L, int R, int d) {
    if (L >= R) return;
    int mid = L + (R - L) / 2;
    std::swap(a[L], a[mid]);
    int pivot = charAt(a[L], d);
    int lt = L, gt = R;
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
    sortRec(a, L, lt - 1, d);
    if (pivot >= 0) sortRec(a, lt, gt, d + 1);
    sortRec(a, gt + 1, R, d);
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
        sortRec(a, 0, n - 1, 0);
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double timeUs = std::chrono::duration<double, std::micro>(t1 - t0).count();

    for (const auto& s : a) {
        std::cout << s << "\n";
    }
    std::cerr << timeUs << " " << g_cmp << "\n";
    return 0;
}
