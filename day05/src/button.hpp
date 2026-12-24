#pragma once
#include <memory>
#include <string>
#include <string_view>

class Button {
  public:
    // virtual tells the compiler to choose which version of a method to call based on the object’s
    // actual type at runtime, not the type of the variable that refers to it.
    // With virtual on Button::press, the call goes to PrintButton::press.
    // this is kind of the opposite of what happens in java, python etc where this happens by
    // default
    virtual ~Button() = default;
    // 0 is needed bc virtual says 'i promise to define this somewhere' which we have not
    virtual std::string press(std::string value) const = 0;

    //              self        child       other
    // public:      visible     visible     visible
    // protected    visible     visible     no
    // private      visible     no          no
  protected:
    // not being used but keeping it for the note below
    static constexpr char left_bracket = '[';
    static constexpr char right_bracket = ']';
    // constexpr: value is known at compile time
    // const: cannot be modified
    // static:
    //      - static attribute: One copy shared by all objects of the class, not one per object.
    //      - a static function means it belongs to the class
    //      - static variable in function: initialised once, kept between calls
    //      - static variable globally: initialised once and only one copy in the .cpp file plus
    //      everything it #includes.
};

// we must return a string, because:
// - all the subclasses of button are different shaped and sized and the caller cannot reserve the
// required space in advance
// - also because if parse_button returned a value, and we're expecting the output to be of type
// Button then c++ will 'slice' it such that only the 'Button' parts of the value is returned why do
// we return a unique_ptr?
// - so that the it'll get deleted automatically when the pointer owning it goes out of scope
// - if it were just Button* then the caller must remember to delete it after we're done with it,
// otherwise the memory will leak
// - std::shared_ptr would say multiple owners share the object - it'll count number of references
// and only delete when all gone
std::unique_ptr<Button> parse_button(std::string_view button_str);