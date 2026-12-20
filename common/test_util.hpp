#pragma once

#include <format>
#include <stdexcept>
#include <string_view>

template <typename Actual, typename Expected>
void expect_equal(const Actual& actual, const Expected& expected, std::string_view message) {
    if (!(actual == expected)) {
        throw std::logic_error(std::vformat(message, std::make_format_args(actual, expected)));
    }
}
