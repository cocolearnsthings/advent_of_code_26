// Mirrors the standalone exercise in practice/python/two_sum/src/solution.py.
#include <iostream>
#include <vector>

long long final_altitude(const std::vector<int>& changes) {
    long long altitude = 0;
    for (int change : changes) {
        altitude += change;
    }
    return altitude;
}

int main() {
    std::vector<int> changes;
    int change = 0;
    while (std::cin >> std::ws && !std::cin.eof()) {
        if (!(std::cin >> change)) {
            std::cerr << "Expected a signed integer at move " << changes.size() + 1 << '\n';
            return 1;
        }
        changes.push_back(change);
    }

    std::cout << final_altitude(changes) << '\n';
}
