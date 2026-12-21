#include "common/input.hpp"
#include "solution.hpp"
#include <cctype>
#include <exception>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

long long sum_block_lengths(const std::vector<std::string>& lines) {
    long long total_length = 0;
    for (const std::string& line : lines) {
        if (line.empty()) {
            continue;
        }
        total_length += static_cast<long long>(find_min_repeatable(line).block.size());
    }
    return total_length;
}

long long single_barcode_block_length(std::string_view document) {
    std::string barcode(document);
    std::erase_if(barcode, [](unsigned char c) { return std::isspace(c); });
    return static_cast<long long>(find_min_repeatable(barcode).block.size());
}

int main() {
    try {
        const std::string file = "day04/input.txt";

        std::cout << "Part 1: total length " << sum_block_lengths(read_lines(file)) << '\n';
        std::cout << "Part 2: " << single_barcode_block_length(read_file(file)) << '\n';

    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
