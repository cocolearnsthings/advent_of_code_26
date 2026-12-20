#include "largest.hpp"
#include "top.hpp"
#include <chrono>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

// Runs the naive and the std::nth_element implementations on the file.
// Prints the 3 largest numbers and the elapsed time for each implementation.
// this is a detour to the actual problem just warming up
void compare_implementations(const std::string& file_path) {
    using Largest3 = std::function<std::vector<int>(const std::string&)>;
    using Clock = std::chrono::steady_clock;

    const std::function<void(const std::string&, const Largest3&)> run_and_print =
        [&file_path](const std::string& label, const Largest3& largest_3) {
            const Clock::time_point start = Clock::now();
            const std::vector<int> top_3 = largest_3(file_path);
            const Clock::duration elapsed = Clock::now() - start;

            std::cout << label << ":";
            for (int n : top_3) {
                std::cout << ' ' << n;
            }
            const long long microseconds =
                std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();
            std::cout << " (" << microseconds << " us)\n";
        };

    run_and_print("naive", largest_3_numbers_naive);
    run_and_print("nth_element", largest_3_numbers);
}

void show_most_common(const std::string& file_path) {
    const MostCommonAndProduct common = most_common_and_product(file_path);

    std::cout << "\nMost Common\n";

    for (std::string_view item : common.most_common) {
        std::cout << " * " << item << "\n";
    }
    std::cout << "\nMost Common Product:\n" << common.most_common_product << "\n";

    std::cout << "\nLeast Common\n";
    for (std::string_view item : common.least_common) {
        std::cout << " * " << item << "\n";
    }
    std::cout << "\nLeast Common Product:\n" << common.least_common_product << "\n";
}

int main() {
    try {
        const std::string file = "day01/input.txt";
        std::cout << "Largest 3\n";
        compare_implementations(file);

        // no tests this time :) just raw dogging the prints
        show_most_common(file);
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
