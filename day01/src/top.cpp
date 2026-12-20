#include "top.hpp"
#include "common/input.hpp"
#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<std::string> top_k_most_common(const std::vector<std::string>& lines, std::size_t k,
                                           bool largest) {
    std::unordered_map<std::string, int> counts;
    for (const std::string& line : lines) {
        counts[line]++;
    }

    std::vector<std::pair<std::string, int>> counts_pairs(counts.begin(), counts.end());

    auto comp = [largest](const std::pair<std::string, int>& a,
                          const std::pair<std::string, int>& b) {
        return largest ? a.second > b.second : a.second < b.second;
    };

    std::size_t k_pos = std::min(k, counts_pairs.size());
    std::nth_element(counts_pairs.begin(),
                     counts_pairs.begin() + static_cast<std::ptrdiff_t>(k_pos), counts_pairs.end(),
                     comp);
    counts_pairs.resize(k_pos);

    std::vector<std::string> selected;
    for (const std::pair<std::string, int>& item : counts_pairs) {
        selected.push_back(item.first);
    }

    return selected;
}

MostCommonAndProduct most_common_and_product(const std::string& file_path) {
    const std::vector<std::string> lines = read_lines(file_path);
    std::vector<std::string> most_common_str = top_k_most_common(lines, 3, true);
    std::vector<std::string> least_common_str = top_k_most_common(lines, 3, false);

    long long most_common_product = 1;
    for (const std::string& str : most_common_str) {
        most_common_product *= std::stoll(str);
    }
    long long least_common_product = 1;
    for (const std::string& str : least_common_str) {
        least_common_product *= std::stoll(str);
    }
    return {.most_common = most_common_str,
            .most_common_product = most_common_product,
            .least_common = least_common_str,
            .least_common_product = least_common_product};
}
