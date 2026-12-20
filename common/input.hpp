#pragma once

#include <string>
#include <vector>

std::string trim(const std::string& s);
std::vector<std::string> read_lines(const std::string& file_path);

// Returns the full contents of the file. The result includes each newline character.
std::string read_file(const std::string& file_path);
