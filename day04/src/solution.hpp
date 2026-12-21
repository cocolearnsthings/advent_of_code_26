#pragma once

#include <string>
#include <string_view>

struct MinimumRepeatableBlock {
    std::string block;
};

// Returns the shortest instruction block that prints the barcode when the printer repeats it.
// A '?' in the barcode accepts each color.
MinimumRepeatableBlock find_min_repeatable(std::string_view input);
