#include "../src/solution.hpp"
#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string_view>

void test_final_altitude() {
    assert(final_altitude({4, -1, 3, -6, -2, 3}) == 1);
    assert(final_altitude({}) == 0);
    assert(final_altitude({-3, -1, -2}) == -6);
    assert(final_altitude({2, -2, 0, 2}) == 2);
    assert(final_altitude({1, -2, 5, -7}) == -3);
    assert(final_altitude({2'000'000'000, 2'000'000'000}) == 4'000'000'000LL);
}

void test_highest_altitude() {
    assert(highest_altitude({4, -1, 3, -6, -2, 3}) == 6);
    assert(highest_altitude({}) == 0);
    assert(highest_altitude({-3, -1, -2}) == 0);
    assert(highest_altitude({2, -2, 0, 2}) == 2);
    assert(highest_altitude({1, -2, 5, -7}) == 4);
    assert(highest_altitude({2'000'000'000, 2'000'000'000}) == 4'000'000'000LL);
}

void test_first_below_ground() {
    assert(first_below_ground({4, -1, 3, -6, -2, 3}) == 5);
    assert(first_below_ground({}) == 0);
    assert(first_below_ground({-3, -1, -2}) == 1);
    assert(first_below_ground({2, -2, 0, 2}) == 0);
    assert(first_below_ground({1, -2, 5, -7}) == 2);
    assert(first_below_ground({2'000'000'000, 2'000'000'000}) == 0);
}

// argc	Argument count	2
// argv	Argument vector	["./build/day00-tests", "part1"]
// these are all identical
// char* argv[]
// char *argv[]
// char * argv[]
// char*argv[]
int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Expected one stage. Use test, part1 or part2.\n";
        return 1;
    }
    // string_view is A type that provides a read-only view of a string
    // std::string — owns a copy
    std::string_view stage = argv[1];
    if (stage != "test" && stage != "part1" && stage != "part2") {
        std::cerr << "Unknown stage '" << stage << "'. Use test, part1 or part2.\n";
        return 1;
    }

    try {
        test_final_altitude();
        if (stage == "part1" || stage == "part2") {
            test_highest_altitude();
        }
        if (stage == "part2") {
            test_first_below_ground();
        }

    // logic_error is the exception class
    // catch (std::logic_error error) will create a copy of the error
    } catch (const std::logic_error& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    std::cout << "All assertions passed for " << stage << ".\n";
}
