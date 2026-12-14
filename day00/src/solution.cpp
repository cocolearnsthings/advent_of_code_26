#include "solution.hpp"

long long final_altitude(const std::vector<int>& changes) {
    long long altitude = 0;
    for (int change : changes) {
        altitude += change;
    }
    return altitude;
}

// [[maybe_unused]] is a C++ attribute (introduced in C++17) that tells the compiler it's okay if something isn't used.
// otherwise you may get compiler warning warning: unused parameter 'changes' [-Wunused-parameter]
// similar to a java annotation @SuppressWarnings("unused")
long long highest_altitude(const std::vector<int>& changes) {
    long long max_altitude = 0;
    long long altitude = 0;
    for (int change : changes) {
        altitude += change;
        // this can be replaced by max_altitude = std::max(max_altitude, altitude);
        if (altitude > max_altitude) {
            max_altitude = altitude;
        }
    }
    return max_altitude;
}

int first_below_ground(const std::vector<int>& changes) {
    long long altitude = 0;
    int move = 0;
    for (int change : changes) {
        ++move;
        altitude += change;
        if (altitude < 0) {
            return move;
        }
    }
    return 0;
}
