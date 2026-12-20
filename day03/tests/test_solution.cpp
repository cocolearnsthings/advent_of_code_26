#include "../src/solution.hpp"
#include "common/test_util.hpp"
#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

struct Example {
    // The text starts with one newline that is not part of the puzzle input.
    std::string grid;
    long long squares;
};

const std::vector<Example> examples = {
    {.grid = R"(
    #..#
    .##.
    .##.
    #..#
    )",
     .squares = 2},
    {.grid = R"(
    #...#
    .....
    ..#.#
    .....
    #.#.#
    )",
     .squares = 2},
    {.grid = R"(
    #...#..
    .......
    ..#...#
    .......
    #...#..
    .......
    ..#...#
    )",
     .squares = 2},
    {.grid = R"(
.##..
.##.#
.....
#.##.
..##.
)",
     .squares = 2},
    {.grid = R"(
#.#.#
.....
#.#.#
.....
#.#.#
)",
     .squares = 5},
    {.grid = R"(
#####
#####
#####
#####
#####
)",
     .squares = 30},
};

void test_part1() {
    for (const Example& example : examples) {
        const std::string input = example.grid.substr(1);
        const std::string message = "count_squares: got {}, expected {} for this grid:\n" + input;
        expect_equal(count_squares(input), example.squares, message);
    }

    const std::string ragged_grid = "#.#\n#.\n#.#\n";
    bool rejected = false;
    try {
        count_squares(ragged_grid);
    } catch (const std::invalid_argument&) {
        rejected = true;
    }
    if (!rejected) {
        throw std::runtime_error("count_squares did not reject this ragged grid:\n" + ragged_grid);
    }
}

void test_part2() {
    std::cerr << "[dummy] day03 part2 has no examples. Add them to test_part2 in "
                 "day03/tests/test_solution.cpp.\n";
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Expected one stage. Use test, part1 or part2.\n";
        return 1;
    }
    std::string_view stage = argv[1];
    if (stage != "test" && stage != "part1" && stage != "part2") {
        std::cerr << "Unknown stage '" << stage << "'. Use test, part1 or part2.\n";
        return 1;
    }

    try {
        if (stage == "test" || stage == "part1") {
            test_part1();
        }
        if (stage == "test" || stage == "part2") {
            test_part2();
        }
    } catch (const std::exception& error) {
        std::cerr << "FAILED: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All assertions passed for " << stage << ".\n";
}
