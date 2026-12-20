#include "solution.hpp"
#include <stdexcept>
#include <string>
#include <unordered_map>

const std::unordered_map<char, int> COLOUR_TO_INDEX = {
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};
const int COLOUR_COUNT = static_cast<int>(COLOUR_TO_INDEX.size());
const char START_COLOUR = 'r';

int colour_index(char colour) {
    const std::unordered_map<char, int>::const_iterator entry = COLOUR_TO_INDEX.find(colour);
    if (entry == COLOUR_TO_INDEX.end()) {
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
    const int steps = (colour_index(b) - colour_index(a) + COLOUR_COUNT) % COLOUR_COUNT;
    return steps == 0 ? COLOUR_COUNT : steps;
}

long long distance_travelled(const std::string& program) {
    long long distance = 0;
    char current = START_COLOUR;
    for (char next : program) {
        distance += distance_between(current, next);
        current = next;
    }
    return distance;
}
