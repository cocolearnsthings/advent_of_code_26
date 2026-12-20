#include "solution.hpp"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    // A relative path resolves from the directory where you start the program.
    // Start the program from the repository root.
    const std::string input_path = "day00/example.txt";
    std::ifstream input(input_path);
    if (!input) {
        std::cerr << "Could not open input file: " << input_path << '\n';
        return 1;
    }

    // std:: means look inside the C++ standard library namespace.
    // can import instead like using std::vector;
    // std::vector<int> is a dynamic sized list
    // std::array<int, 5> is a fixed sized list of size 5, like int[5] in java
    // std::array<int, 5> is essentially a modern C++ wrapper around a traditional C-style array
    // (int arr[5]). std::array gives you some functionality for free
    std::vector<int> changes;
    int change = 0;

    // input is a file input stream. std::cin is the same type of stream for standard input.
    // >> is an extraction operator, reads it from left stores it in right
    // ws stands for whitespace, it consumes any whitespace
    // input >> std::ws: returns a reference to the input stream (eg. equivalent to std::istream&
    // result = input >> std::ws;) C++ allows classes to define how their objects are converted to
    // other types. This is called operator overloading in the broader sense for an input stream,
    // bool is true as long as it !fail()
    while (input >> std::ws && !input.eof()) {
        if (!(input >> change)) {
            std::cerr << "Expected a signed integer at move " << changes.size() + 1 << '\n';
            return 1;
        }
        changes.push_back(change);
    }

    std::cout << final_altitude(changes) << '\n';
    std::cout << highest_altitude(changes) << '\n';
    std::cout << first_below_ground(changes) << '\n';
}