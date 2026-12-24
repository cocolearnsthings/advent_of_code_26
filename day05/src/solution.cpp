#include "solution.hpp"
#include "button.hpp"
#include <cstddef>
#include <memory>
#include <optional>
#include <set>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {
long long sum_of_reachable(std::string_view input, std::optional<int> max_presses,
                           std::optional<std::size_t> max_digits);
} // namespace

long long part1(std::string_view input) { return sum_of_reachable(input, 3, std::nullopt); }

long long part2(std::string_view input) { return sum_of_reachable(input, std::nullopt, 4); }

namespace {
long long sum_of_reachable(std::string_view input, std::optional<int> max_presses,
                           std::optional<std::size_t> max_digits) {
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
    // once current_set becomes empty (no new numbers can be found) then we stop
    // OR max_presses is set
    for (int presses = 0; !current_set.empty() && (!max_presses || presses < *max_presses);
         ++presses) {
        // for each press
        std::vector<std::string> next_set;
        // loop through the current possible display value
        for (const std::string& current_display : current_set) {
            // press each button
            for (const std::unique_ptr<Button>& button : buttons) {
                std::string pressed = button->press(current_display);
                // A button that would exceed the screen does nothing, so the display keeps
                // current_display, which is already in seen.
                if (max_digits && pressed.size() > *max_digits) {
                    continue;
                }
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
} // namespace
