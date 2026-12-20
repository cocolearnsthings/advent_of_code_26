#include "common/input.hpp"
#include "solution.hpp"
#include <iostream>
#include <exception>
#include <string>

int main() {
    try {
        const std::string file = "day02/input.txt";
        const std::string program = read_file(file);

        std::cout << "Part 1: " << distance_travelled(program) << '\n';
        std::cout << "Part 2: " << find_longest_path(program).length << '\n';

    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
