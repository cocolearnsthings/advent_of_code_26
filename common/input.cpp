#include "common/input.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

std::string trim(const std::string& s) {
    const char *whitespace = " \t\r\n\f\v";
    const size_t first = s.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        // no non-whitespace character found
        return "";
    }
    const size_t last = s.find_last_not_of(whitespace);
    return s.substr(first, last - first + 1);
}

std::vector<std::string> read_lines(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file) {
        throw std::runtime_error("could not open input file: " + file_path);
    }
    std::vector<std::string> lines;
    std::string current;
    while (std::getline(file, current)) {
        lines.push_back(trim(current));
    }
    return lines;
}

std::string read_file(const std::string& file_path) {
    std::ifstream file(file_path);
    if (!file) {
        throw std::runtime_error("could not open input file: " + file_path);
    }
    std::ostringstream contents;
    contents << file.rdbuf();
    return trim(contents.str());
}
