#include "../src/solution.hpp"
#include "common/test_util.hpp"
#include <exception>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

struct Example {
    std::string input;
    long long answer;
};

const std::vector<Example> part1_examples = {
    {.input = "[9] [*9] [/2] [1->9] [oct] [bksp]", .answer = 4268}};
const std::vector<Example> part2_examples = {
    {.input = "[9] [*9] [/2] [1->9] [oct] [bksp]", .answer = 35332647}};

void test_part1() {
    for (const Example& example : part1_examples) {
        expect_equal(part1(example.input), example.answer,
                     "part1: got {}, expected {} for this input: " + example.input);
    }
}

void test_part2() {
    for (const Example& example : part2_examples) {
        expect_equal(part2(example.input), example.answer,
                     "part2: got {}, expected {} for this input: " + example.input);
    }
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
        if (stage != "part2") {
            test_part1();
        }
        if (stage != "part1") {
            test_part2();
        }
    } catch (const std::exception& error) {
        std::cerr << "FAILED: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All assertions passed for " << stage << ".\n";
}
