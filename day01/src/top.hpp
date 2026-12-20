#pragma once

#include <cstddef>
#include <string>
#include <vector>

struct MostCommonAndProduct {
    std::vector<std::string> most_common;
    long long product;
};

std::vector<std::string> top_k_most_common(const std::vector<std::string>& lines, std::size_t k);
MostCommonAndProduct most_common_and_product(const std::string& file_path);
