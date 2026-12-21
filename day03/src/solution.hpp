#pragma once

#include <string>
#include <string_view>

long long count_squares(const std::string& input);
long long count_squares(const std::string& input, bool include_rotated);
long long part2(std::string_view input);
