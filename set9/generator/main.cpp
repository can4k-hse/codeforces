#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <algorithm>
#include <cstdlib>

static const std::string ALPHABET =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "!@#%:;^&*()-";

static const int MIN_LEN = 10;
static const int MAX_LEN = 200;

static std::mt19937 rng;

std::string randomString(int minLen, int maxLen) {
    std::uniform_int_distribution<int> lenDist(minLen, maxLen);
    std::uniform_int_distribution<int> charDist(0, (int)ALPHABET.size() - 1);
    int len = lenDist(rng);
    std::string s;
    s.reserve(len);
    for (int i = 0; i < len; i++) {
        s += ALPHABET[charDist(rng)];
    }
    return s;
}

std::vector<std::string> generateRandom(int size) {
    std::vector<std::string> result;
    result.reserve(size);
    for (int i = 0; i < size; i++) {
        result.push_back(randomString(MIN_LEN, MAX_LEN));
    }
    return result;
}

std::vector<std::string> generateReverseSorted(int size) {
    std::vector<std::string> result = generateRandom(size);
    std::sort(result.begin(), result.end(), std::greater<std::string>());
    return result;
}

std::vector<std::string> generateAlmostSorted(int size, int swaps) {
    std::vector<std::string> result = generateRandom(size);
    std::sort(result.begin(), result.end());
    if (size < 2) {
        return result;
    }
    std::uniform_int_distribution<int> idxDist(0, size - 1);
    for (int i = 0; i < swaps; i++) {
        int a = idxDist(rng);
        int b = idxDist(rng);
        std::swap(result[a], result[b]);
    }
    return result;
}

std::vector<std::string> generateWithCommonPrefix(int size, int prefixLen) {
    std::string prefix = randomString(prefixLen, prefixLen);
    std::vector<std::string> result;
    result.reserve(size);
    std::uniform_int_distribution<int> lenDist(MIN_LEN, MAX_LEN);
    for (int i = 0; i < size; i++) {
        int totalLen = lenDist(rng);
        int tailLen = std::max(0, totalLen - prefixLen);
        std::string s = prefix + randomString(tailLen, tailLen);
        result.push_back(s);
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        std::cerr << "Usage: generator <type> <size> <seed>\n";
        std::cerr << "Types: random reverseSorted almostSorted commonPrefix\n";
        return 1;
    }

    std::string type = argv[1];
    int size = std::atoi(argv[2]);
    unsigned int seed = (unsigned int)std::atoi(argv[3]);

    rng.seed(seed);

    std::vector<std::string> data;
    if (type == "random") {
        data = generateRandom(size);
    } else if (type == "reverseSorted") {
        data = generateReverseSorted(size);
    } else if (type == "almostSorted") {
        data = generateAlmostSorted(size, 20);
    } else if (type == "commonPrefix") {
        data = generateWithCommonPrefix(size, 5);
    } else {
        std::cerr << "Unknown type: " << type << "\n";
        return 1;
    }

    std::cout << size << "\n";
    for (const auto& s : data) {
        std::cout << s << "\n";
    }
    return 0;
}
