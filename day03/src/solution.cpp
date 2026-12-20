#include "solution.hpp"
#include "common/input.hpp"
#include <algorithm>
#include <cstddef>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {
constexpr char tree = '#';

std::vector<std::string> parse_grid(const std::string& input) {
    std::vector<std::string> lines;
    std::istringstream stream(input);
    std::string line;
    while (std::getline(stream, line)) {
        std::string row = trim(line);
        if (row.empty()) {
            continue;
        }
        if (!lines.empty() && row.size() != lines[0].size()) {
            throw std::invalid_argument("grid row " + std::to_string(lines.size()) + " has " +
                                        std::to_string(row.size()) + " characters; row 0 has " +
                                        std::to_string(lines[0].size()) +
                                        ". All rows must have the same length.");
        }
        lines.push_back(std::move(row));
    }

    return lines;
}

bool is_square(const std::vector<std::string>& grid, std::size_t start_x, std::size_t start_y,
               std::size_t size) {
    if (grid.empty()) {
        return false;
    }
    std::size_t width = grid[0].size();
    std::size_t height = grid.size();

    if (start_x >= width || start_y >= height) {
        throw std::logic_error("Accessing a point that is out of bounds");
    }
    if (start_x + size >= width || start_y + size >= height) {
        throw std::logic_error("Accessing a point that is out of bounds");
    }

    char a = grid[start_y][start_x];
    char b = grid[start_y][start_x + size];
    char c = grid[start_y + size][start_x + size];
    char d = grid[start_y + size][start_x];

    if ((a != tree) || (b != tree) || (c != tree) || (d != tree)) {
        return false;
    }
    return true;
}
} // namespace

long long count_squares(const std::string& input) {
    std::vector<std::string> grid = parse_grid(input);

    if (grid.size() <= 0) {
        return 0;
    }

    std::size_t width = grid[0].size();
    std::size_t height = grid.size();

    long long total_squares = 0;

    // go through every position
    // for every position that is a tree, look for a square
    for (std::size_t i = 0; i < height; i++) {
        // i: row, y
        for (std::size_t j = 0; j < width; j++) {
            // j: col, x
            if (grid[i][j] != tree) {
                continue;
            }
            // for all sizes between the edge
            std::size_t max_square_size_current = std::min(width - j, height - i);
            for (std::size_t size = 1; size < max_square_size_current; size++) {
                if (is_square(grid, j, i, size)) {
                    total_squares++;
                }
            }
        }
    }

    return total_squares;
}

long long part2([[maybe_unused]] std::string_view input) {
    throw std::logic_error(
        "[dummy] day03 part2 is not implemented. Write it in day03/src/solution.cpp.");
}
