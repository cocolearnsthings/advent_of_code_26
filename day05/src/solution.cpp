#include "solution.hpp"
#include "button.hpp"
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

long long part1(std::string_view input) {
    std::vector<std::unique_ptr<Button>> buttons;

    // std::istringstream stream(std::string(input)); is
    // mistakenly read as std::istringstream stream(std::string input);
    // {} locks it in as instantiation
    std::istringstream stream{std::string(input)};
    std::string token;
    while (stream >> token) {
        buttons.push_back(parse_button(token));
    }

    std::set<std::string> seen = {"0"};
    std::vector<std::string> current_set = {"0"};
    for (int presses = 0; presses < 3; ++presses) {
        // for each press
        std::vector<std::string> next_set;
        // loop through the current possible display value
        for (const std::string& current_display : current_set) {
            // press each button
            for (const std::unique_ptr<Button>& button : buttons) {
                std::string pressed = button->press(current_display);
                if (seen.insert(pressed).second) {
                    next_set.push_back(pressed);
                }
            }
        }
        current_set = next_set; // copies
    } // next_set is destroyed here, memory freed

    long long sum = 0;
    for (const std::string& display : seen) {
        sum += std::stoll(display);
    }
    return sum;
}

long long part2(std::string_view input) {
    throw std::logic_error("[scaffold] Day05 part2 has no solution. Write it in "
                           "day05/src/solution.cpp.");
}
