#include "solution.hpp"
#include <array>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>

namespace {

const std::unordered_map<char, int> colour_to_index = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};
constexpr int colour_count = 6;
constexpr char start_colour = 'r';
constexpr std::string_view order = "rvbgyo";

int colour_index(char colour);
int distance_between(char a, char b);

} // namespace

long long distance_travelled(std::string_view program) {
    long long distance = 0;
    char current = start_colour;
    for (char next : program) {
        distance += distance_between(current, next);
        current = next;
    }
    return distance;
}

LongPath find_longest_path(std::string_view program) {
    std::array<long long, colour_count> counts{};
    for (char c : program) {
        counts[static_cast<std::size_t>(colour_index(c))]++; // hijacking for validty checking
    }

    long long total_dist = 0;
    std::string path;
    char current = start_colour;
    for (char next : order) {
        const long long visits = counts[static_cast<std::size_t>(colour_index(next))];
        if (visits == 0) {
            // not visiting this node
            continue;
        }
        total_dist += distance_between(current, next);
        const long long cycles_at_colour =
            (visits - 1) * colour_count; // visits - 1 is 0 if visited ony once
        total_dist += cycles_at_colour;
        path.append(static_cast<std::size_t>(visits), next);
        current = next;
    }

    return {std::move(path), total_dist};
}

namespace {

int colour_index(char colour) {
    const std::unordered_map<char, int>::const_iterator entry = colour_to_index.find(colour);
    if (entry == colour_to_index.end()) {
        throw std::invalid_argument("unknown colour '" + std::string(1, colour) +
                                    "'. Supported colours: r, o, y, g, b, v.");
    }
    return entry->second;
}

int distance_between(char a, char b) {
    // only move forward on a circle of size 6
    // move any negatives absolute distances (backwards moves) into positves
    // by +COLOUR_COUNT, because in another COLOUR_COUNT there will be a repeat
    // then use the modulo to strip cycles
    const int steps = (colour_index(b) - colour_index(a) + colour_count) % colour_count;
    return steps == 0 ? colour_count : steps;
}

} // namespace
