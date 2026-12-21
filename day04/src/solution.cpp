#include "solution.hpp"
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <string_view>

namespace {
constexpr char wildcard = '?';

std::optional<char> repeated_char(std::string_view input, std::size_t start_i,
                                  std::size_t every_k) {
    char found_char = wildcard;
    for (std::size_t i = start_i; i < input.size(); i += every_k) {
        const char current = input[i];
        if (current == wildcard) {
            continue;
        }
        if (found_char == wildcard) {
            found_char = current;
        } else if (current != found_char) {
            return std::nullopt;
        }
    }
    return found_char;
}
} // namespace

MinimumRepeatableBlock find_min_repeatable(std::string_view input) {
    if (input.empty()) {
        throw std::logic_error("The barcode is empty. Give a barcode of one or more colors.");
    }

    for (std::size_t k = 1; k <= input.size(); k++) {
        bool every_char_repeats = true;
        std::string found_block;
        for (std::size_t i = 0; i < k; i++) {
            const std::optional<char> found = repeated_char(input, i, k);
            if (!found) {
                every_char_repeats = false;
                break;
            }
            found_block.push_back(*found);
        }

        if (every_char_repeats) {
            std::replace(found_block.begin(), found_block.end(), wildcard, 'r');
            return {.block = found_block};
        }
    }

    // A block of the full barcode length always repeats, so the loop always returns.
    throw std::logic_error("No block found for the barcode '" + std::string(input) + "'.");
}
