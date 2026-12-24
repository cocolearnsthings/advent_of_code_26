#include "common/input.hpp"
#include "solution.hpp"
#include <exception>
#include <iostream>
#include <string>

int main() {
    try {
        const std::string input = read_file("day05/input.txt");

        std::cout << "Part 1: " << part1(input) << '\n';
        std::cout << "Part 2: " << part2(input) << '\n';

    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
