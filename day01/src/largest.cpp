#include "common/input.hpp"
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

std::vector<int> find_top_k(const std::vector<std::string>& lines, size_t k) {
    std::vector<int> numbers;
    numbers.reserve(lines.size()); // after this, numbers.size() is still 0, but numbers.capacity()
                                   // is at least lines.size()
                                   // do this to avoid numbers having to move to bigger memory
                                   // blocks when reallocating for new members
    for (const std::string& line : lines) {
        numbers.push_back(std::stoi(line));
    }

    k = std::min(k, numbers.size());
    const std::vector<int>::iterator top_k_end =
        numbers.begin() +
        static_cast<std::ptrdiff_t>(k); // cast because Iterator arithmetic uses std::ptrdiff_t,
                                        // which is signed (pointer diffs can be negative)
    std::nth_element(numbers.begin(), top_k_end, numbers.end(), std::greater<int>());
    numbers.resize(k);
    // std::nth_element does not put the k largest numbers in order.
    std::sort(numbers.begin(), numbers.end(), std::greater<int>());
    return numbers;
}

std::vector<int> largest_3_numbers(const std::string& file_path) {
    return find_top_k(read_lines(file_path), 3);
}

std::vector<int> find_top_k_naive(const std::vector<std::string>& lines, size_t k) {
    std::vector<int> top_k;
    if (k == 0)
        return top_k;
    for (const std::string& line : lines) {
        int n = std::stoi(line);

        if (k == top_k.size()) {
            // at capacity
            if (n <= top_k.back()) {
                continue;
            }
            // top_k is at capacity, remove last
            top_k.pop_back();
        }

        top_k.push_back(n);
        size_t i = top_k.size() - 1; // because the last one is already n
        for (; i > 0; i--) {
            if (n <= top_k[i - 1]) {
                // item is now in order, the one in front is bigger than n
                break;
            }
            top_k[i] = top_k[i - 1];
        }
        top_k[i] = n; // n is in its rightful place
    }
    return top_k;
}

std::vector<int> largest_3_numbers_naive(const std::string& file_path) {
    std::vector<std::string> lines = read_lines(file_path);
    return find_top_k_naive(lines, 3);
}