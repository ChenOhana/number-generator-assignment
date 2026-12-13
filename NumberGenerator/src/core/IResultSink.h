#pragma once

#include "Category.h"

#include <span>
#include <string>

namespace numbers {

struct NumberResult {
    int number = 0;
    Category category = Category::Other;
    std::string text;
};

// Destination for processing output (console, pipe, ...).
class IResultSink {
public:
    virtual ~IResultSink() = default;
    virtual void onSelection(std::span<const int> numbers) = 0;
    virtual void onResult(const NumberResult& result) = 0;
};

} // namespace numbers
