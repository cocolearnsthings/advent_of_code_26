#include "common/input.hpp"
#include "solution.hpp"
#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    try {
        const std::string file = "day02/input.txt";
        const std::string program = read_file(file);

        std::cout << "Part 1: " << distance_travelled(program) << '\n';
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
