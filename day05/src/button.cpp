#include "button.hpp"
#include <algorithm> // all_of
#include <cctype>    // isdigit
#include <charconv>  // from_chars
#include <cstddef>   // size_t
#include <ios>       // oct
#include <memory>
#include <sstream>
#include <stdexcept> // invalid_argument
#include <string>
#include <string_view>
#include <system_error> // errc

namespace {
bool is_all_digits(std::string_view text) {
    return !text.empty() && std::all_of(text.begin(), text.end(),
                                        [](unsigned char c) { return std::isdigit(c) != 0; });
}
long long parse_number(std::string_view text) {
    long long value = 0;
    const char *end = text.data() + text.size();
    const std::from_chars_result result = std::from_chars(text.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end) {
        throw std::invalid_argument("Cannot convert '" + std::string(text) + "' to a number");
    }
    return value;
}

// names in an unnamed namespace are already private to the file
// not using `constexpr const std::string& OCT = "oct";` as "oct" creates a temporary string
// object that OCT now binds to at runtime (since "oct" is a character array)
// string_view does not have this problem: it a pointer to the [
constexpr std::string_view OCT = "oct";
constexpr std::string_view REMOVE_RIGHT = "bksp";

// For a class, inheritance is private by default. (unlike for a struct which is public)
class AppendButton : public Button {
  public:
    explicit AppendButton(std::string_view digits) : digits_(digits) {
        if (!is_all_digits(digits)) {
            throw std::invalid_argument("Cannot create AppendButton from '" + std::string(digits) +
                                        "'; expected only digits");
        }
    }

    std::string press(std::string value) const override {
        if (value == "0") {
            return digits_;
        }

        return value + digits_;
    }

  private:
    const std::string digits_;
};

class MultiplyButton : public Button {
  public:
    explicit MultiplyButton(long long multiple) : multiple_(multiple) {}

    std::string press(std::string value) const override {
        return std::to_string(parse_number(value) * multiple_);
    }

  private:
    const long long multiple_;
};

class DivideButton : public Button {
  public:
    explicit DivideButton(long long divisor) : divisor_(divisor) {
        if (divisor_ == 0) {
            throw std::invalid_argument("Cannot create DivideButton with divisor 0");
        }
    }

    std::string press(std::string value) const override {
        return std::to_string(parse_number(value) / divisor_);
    }

  private:
    const long long divisor_;
};

class ReplaceButton : public Button {
  public:
    static constexpr std::string_view arrow = "->";

    explicit ReplaceButton(std::string_view label)
        : from_(digits_of(label.substr(0, arrow_position(label)))),
          to_(digits_of(label.substr(arrow_position(label) + arrow.size()))) {}

    std::string press(std::string value) const override {
        std::size_t position = value.find(from_);
        while (position != std::string::npos) {
            value.replace(position, from_.size(), to_);
            // Continue after the inserted text.
            position = value.find(from_, position + to_.size());
        }
        // turn 000 -> 0.
        return std::to_string(parse_number(value));
    }

  private:
    static std::size_t arrow_position(std::string_view label) {
        const std::size_t position = label.find(arrow);
        if (position == std::string_view::npos) {
            throw std::invalid_argument("Cannot create ReplaceButton from '" + std::string(label) +
                                        "'; expected the form A->B");
        }
        return position;
    }

    static std::string digits_of(std::string_view side) {
        if (!is_all_digits(side)) {
            throw std::invalid_argument(
                "Cannot create ReplaceButton; expected only digits on each side of ->, got '" +
                std::string(side) + "'");
        }
        return std::string(side);
    }

    const std::string from_;
    const std::string to_;
};

class OctalButton : public Button {
  public:
    std::string press(std::string value) const override {
        std::ostringstream octal;
        octal << std::oct << parse_number(value);
        return octal.str();
    }
};

class BackspaceButton : public Button {
  public:
    std::string press(std::string value) const override {
        if (value.size() <= 1) {
            return "0";
        }
        return value.substr(0, value.size() - 1);
    }
};
} // namespace

std::unique_ptr<Button> parse_button(std::string_view button_str) {
    if (button_str.size() < 3 || button_str.front() != '[' || button_str.back() != ']') {
        throw std::invalid_argument("Cannot parse button '" + std::string(button_str) +
                                    "'; expected the form [label]");
    }
    std::string_view label = button_str.substr(1, button_str.size() - 2);

    if (is_all_digits(label)) {
        return std::make_unique<AppendButton>(label);
    }
    if (label.front() == '*') {
        return std::make_unique<MultiplyButton>(parse_number(label.substr(1)));
    }
    if (label.front() == '/') {
        return std::make_unique<DivideButton>(parse_number(label.substr(1)));
    }
    if (label.find(ReplaceButton::arrow) != std::string_view::npos) {
        return std::make_unique<ReplaceButton>(label);
    }
    if (label == OCT) {
        return std::make_unique<OctalButton>();
    }
    if (label == REMOVE_RIGHT) {
        return std::make_unique<BackspaceButton>();
    }

    throw std::invalid_argument("Unknown button '" + std::string(button_str) +
                                "'; supported: [A], [*A], [/A], [A->B], [oct], [bksp]");
}
