#include <iostream>
#include <string>
#include <vector>
#include <chrono>

static long long g_cmp = 0;

int lcpCompare(const std::string& x, const std::string& y, int from) {
    int i = from;
    int nx = (int)x.size();
    int ny = (int)y.size();
    while (i < nx && i < ny) {
        g_cmp++;
        if (x[i] != y[i]) {
            return (unsigned char)x[i] < (unsigned char)y[i] ? -1 : 1;
        }
        i++;
    }
    if (nx == ny) return 0;
    return nx < ny ? -1 : 1;
}

void merge(std::vector<std::string>& a, int L, int mid, int R,
           std::vector<std::string>& buf) {
    int i = L, j = mid + 1, k = L;
    while (i <= mid && j <= R) {
        if (lcpCompare(a[i], a[j], 0) <= 0) {
            buf[k++] = std::move(a[i++]);
        } else {
            buf[k++] = std::move(a[j++]);
        }
    }
    while (i <= mid) buf[k++] = std::move(a[i++]);
    while (j <= R)   buf[k++] = std::move(a[j++]);
    for (int t = L; t <= R; t++) a[t] = std::move(buf[t]);
}

void mergeSort(std::vector<std::string>& a, int L, int R,
               std::vector<std::string>& buf) {
    if (L >= R) return;
    int mid = L + (R - L) / 2;
    mergeSort(a, L, mid, buf);
    mergeSort(a, mid + 1, R, buf);
    merge(a, L, mid, R, buf);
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
        mergeSort(a, 0, n - 1, buf);
    }
    auto t1 = std::chrono::high_resolution_clock::now();
    double timeUs = std::chrono::duration<double, std::micro>(t1 - t0).count();

    for (const auto& s : a) {
        std::cout << s << "\n";
    }
    std::cerr << timeUs << " " << g_cmp << "\n";
    return 0;
}
