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
    {.input = "rgbrgbrgbr", .answer = 3}, {.input = "?rv", .answer = 2},
    {.input = "o??v???y", .answer = 5},   {.input = "??bg?v??", .answer = 4},
    {.input = "??b?????", .answer = 1},   {.input = "???", .answer = 1}};

std::string print_barcode(std::string_view block, std::size_t length) {
    std::string printed;
    for (std::size_t i = 0; i < length; i++) {
        printed.push_back(block[i % block.size()]);
    }
    return printed;
}

bool matches_known_colors(std::string_view printed, std::string_view damaged) {
    for (std::size_t i = 0; i < damaged.size(); i++) {
        if (damaged[i] != '?' && damaged[i] != printed[i]) {
            return false;
        }
    }
    return true;
}

void test_part1() {
    for (const Example& example : part1_examples) {
        const MinimumRepeatableBlock res = find_min_repeatable(example.input);

        expect_equal(static_cast<long long>(res.block.size()), example.answer,
                     "part1: got length {} (block " + res.block +
                         "), expected {} for this input: " + example.input);

        const std::string printed = print_barcode(res.block, example.input.size());
        expect_equal(matches_known_colors(printed, example.input), true,
                     "part1: block " + res.block + " prints " + printed +
                         ", which does not match the known colors (got {}, expected {}) of "
                         "this input: " +
                         example.input);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Expected one stage. Use test or part1.\n";
        return 1;
    }
    std::string_view stage = argv[1];
    if (stage != "test" && stage != "part1") {
        std::cerr << "Unknown stage '" << stage
                  << "'. Day04 has tests for part1 only. Use test or part1.\n";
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
