#include "solution.hpp"
#include <iostream>
#include <vector>

int main() {
    //std:: means look inside the C++ standard library namespace.
    //can import instead like using std::vector;
    //std::vector<int> is a dynamic sized list
    //std::array<int, 5> is a fixed sized list of size 5, like int[5] in java
    //std::array<int, 5> is essentially a modern C++ wrapper around a traditional C-style array (int arr[5]).
    //std::array gives you some functionality for free
    std::vector<int> changes;
    int change = 0;

    // std::cin is the standard input stream.
    // >> is an extraction operator, reads it from left stores it in right
    // ws stands for whitespace, it consumes any whitespace
    // std::cin >> std::ws: returns a reference to the input stream (eg. equivalent to std::istream& result = std::cin >> std::ws;)
    // C++ allows classes to define how their objects are converted to other types.
    // This is called operator overloading in the broader sense
    // for std::cin, bool is true as long as it !fail()
    while (std::cin >> std::ws && !std::cin.eof()) {
        if (!(std::cin >> change)) {
            std::cerr << "Expected a signed integer at move " << changes.size() + 1 << '\n';
            return 1;
        }
        changes.push_back(change);
    }

    std::cout << final_altitude(changes) << '\n';
    std::cout << highest_altitude(changes) << '\n';
    std::cout << first_below_ground(changes) << '\n';
}
// the loop written more explicitly:
// while (true) {
//     std::cin >> std::ws;

//     if (!std::cin) {
//         break;
//     }

//     if (std::cin.eof()) {
//         break;
//     }

//     // Loop body
// }
