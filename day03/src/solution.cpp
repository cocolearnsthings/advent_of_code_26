#include "solution.hpp"
#include "common/input.hpp"
#include <algorithm>
#include <array>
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

// a special case of the dx,dy thinking for unrotated squares, using the size as the 'anchoring
// concept'
// unused, kept as a reference to v1
[[maybe_unused]] bool is_square(const std::vector<std::string>& grid, std::size_t start_x,
                                std::size_t start_y, std::size_t size) {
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

bool in_bounds(std::ptrdiff_t width, std::ptrdiff_t height, std::ptrdiff_t x, std::ptrdiff_t y) {
    if (x < 0 || x >= width) {
        return false;
    }
    if (y < 0 || y >= height) {
        return false;
    }
    return true;
}

// we consider each point on the square to be a vector upon the starting (x,y)
// ie, B: (x + dx, y + dy)
// to get C, we need to rotate dx,dy through the grid coordinate system (where positive y is
// downward) so after 90 degree anticlockwise, it is (-dy, dx) hence C is (x + dx - dy, y + dy + dx)
// D we can project on the original (x,y), after rotating dx,dy 90 anti-clockwise degrees to (-dy,
// dx) hence D is (x - dy, y + dx)
bool is_square(const std::vector<std::string>& grid, std::ptrdiff_t start_x, std::ptrdiff_t start_y,
               std::ptrdiff_t dx, std::ptrdiff_t dy) {
    if (grid.empty()) {
        return false;
    }
    const std::ptrdiff_t width = static_cast<std::ptrdiff_t>(grid[0].size());
    const std::ptrdiff_t height = static_cast<std::ptrdiff_t>(grid.size());

    // Each pair is (x, y), which is (column, row).
    const std::array<std::pair<std::ptrdiff_t, std::ptrdiff_t>, 4> corners = {{
        {start_x, start_y},
        {start_x + dx, start_y + dy},
        {start_x + dx - dy, start_y + dy + dx},
        {start_x - dy, start_y + dx},
    }};

    for (const std::pair<std::ptrdiff_t, std::ptrdiff_t>& corner : corners) {
        if (!in_bounds(width, height, corner.first, corner.second)) {
            return false;
        }
        const std::size_t row = static_cast<std::size_t>(corner.second);
        const std::size_t column = static_cast<std::size_t>(corner.first);
        if (grid[row][column] != tree) {
            return false;
        }
    }
    return true;
}

long long check_all_squares_from_starting(const std::vector<std::string>& grid,
                                          std::ptrdiff_t start_x, std::ptrdiff_t start_y,
                                          bool include_rotated) {
    const std::ptrdiff_t width = static_cast<std::ptrdiff_t>(grid[0].size());
    const std::ptrdiff_t height = static_cast<std::ptrdiff_t>(grid.size());

    long long n_squares = 0;

    if (!include_rotated) {
        const std::ptrdiff_t max_square_size = std::min(width - start_x, height - start_y);
        for (std::ptrdiff_t size = 1; size < max_square_size; size++) {
            if (is_square(grid, start_x, start_y, size, 0)) {
                n_squares++;
            }
        }
        return n_squares;
    }

    // dx starts at 1 to make sure:
    // - we never encounter dx = dy = 0 (square is a dot)
    // - (dx,dy) = (0,1) is not a valid case for sure since the rest of the square will be to the
    // left of A, meaning it wouldn't been counted by a prior point for A to the left
    for (std::ptrdiff_t dx = 1; dx < width - start_x; dx++) {
        for (std::ptrdiff_t dy = 0; dy < height - start_y; dy++) {
            if (is_square(grid, start_x, start_y, dx, dy)) {
                n_squares++;
            }
        }
    }
    return n_squares;
}
} // namespace

long long count_squares(const std::string& input) { return count_squares(input, false); }

long long count_squares(const std::string& input, bool include_rotated) {
    std::vector<std::string> grid = parse_grid(input);

    if (grid.empty()) {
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

            const std::ptrdiff_t x = static_cast<std::ptrdiff_t>(j);
            const std::ptrdiff_t y = static_cast<std::ptrdiff_t>(i);
            total_squares += check_all_squares_from_starting(grid, x, y, include_rotated);
        }
    }

    return total_squares;
}

long long part2(std::string_view input) { return count_squares(std::string(input), true); }
