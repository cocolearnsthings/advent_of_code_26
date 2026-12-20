#pragma once

#include <format>
#include <string>
#include <string_view>

struct LongPath {
    std::string path;
    long long length;

    bool operator==(const LongPath& other) const = default;
};

long long distance_travelled(std::string_view program);
LongPath find_longest_path(std::string_view program);

// Lets std::format print a LongPath as "path, length".
template <> struct std::formatter<LongPath> : std::formatter<std::string> {
    std::format_context::iterator format(const LongPath& long_path,
                                         std::format_context& context) const {
        return std::formatter<std::string>::format(
            std::format("{}, {}", long_path.path, long_path.length), context);
    }
};
