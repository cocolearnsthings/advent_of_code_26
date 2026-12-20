#include "../src/solution.hpp"
#include "common/test_util.hpp"
#include <exception>
#include <iostream>
#include <string>
#include <string_view>

void test_part1() {
    expect_equal(distance_travelled("obbvb"), 16, "obbvb: got {}, expected {}");
    expect_equal(distance_travelled("roygbv"), 11, "roygbv: got {}, expected {}");
    expect_equal(distance_travelled("vbgyor"), 30, "vbgyor: got {}, expected {}");
    expect_equal(distance_travelled("vvvvvv"), 35, "vvvvvv: got {}, expected {}");
}

void test_part2() {
    expect_equal(find_longest_path("rybryb"), LongPath{"rrbbyy", 32},
                 "rybryb: got {}, expected {}");
    expect_equal(find_longest_path("vrvbvg"), LongPath{"rvvvbg", 33},
                 "vrvbvg: got {}, expected {}");
    expect_equal(find_longest_path("groovyyoyo"), LongPath{"rvgyyyoooo", 55},
                 "groovyyoyo: got {}, expected {}");
    expect_equal(find_longest_path("roygbvroygbvroygbv"), LongPath{"rrrvvvbbbgggyyyooo", 103},
                 "roygbvroygbvroygbv: got {}, expected {}");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Expected one stage. Use test, part1 or part2.\n";
        return 1;
    }
    std::string_view stage = argv[1];
    if (stage != "test" && stage != "part1" && stage != "part2") {
        std::cerr << "Unknown stage '" << stage << "'. Use test, part1 or part2.\n";
        return 1;
    }

    try {
        if (stage == "test" || stage == "part1") {
            test_part1();
        }
        if (stage == "test" || stage == "part2") {
            test_part2();
        }
    } catch (const std::exception& error) {
        std::cerr << "FAILED: " << error.what() << '\n';
        return 1;
    }

    std::cout << "All assertions passed for " << stage << ".\n";
}
