#pragma once

#include "Category.h"

#include <string>

namespace numbers {

// The outcome of processing one number: its category and the text
// produced by that category's action.
struct NumberResult {
    int number = 0;
    Category category = Category::Other;
    std::string text;
};

} // namespace numbers
