// Mirrors day00/tests/test_solution.cpp.

#include "../src/solution.hpp"
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>

// Throws std::logic_error if distance_travelled(program) is not equal to expected.
// The message of the error shows the program, the result and the expected value.
void expect_distance(const std::string& program, long long expected) {
    const long long actual = distance_travelled(program);
    if (actual != expected) {
        throw std::logic_error("distance_travelled(\"" + program + "\") returned " +
                               std::to_string(actual) + ". Expected " + std::to_string(expected) +
                               ".");
    }
}

void test_part1() {
    expect_distance("obbvb", 16);
    expect_distance("roygbv", 11);
    expect_distance("vbgyor", 30);
    expect_distance("vvvvvv", 35);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Expected one stage. Use test or part1.\n";
        return 1;
    }
    std::string_view stage = argv[1];
    if (stage != "test" && stage != "part1") {
        std::cerr << "Unknown stage '" << stage << "'. Use test or part1.\n";
        return 1;
    }

    try {
        test_part1();
    } catch (const std::exception& error) {
        std::cerr << "FAILED: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All assertions passed for " << stage << ".\n";
}
