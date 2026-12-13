#pragma once

#include "CategoryHandlers.h"
#include "IResultSink.h"

#include <array>
#include <memory>
#include <span>
#include <string>

namespace numbers {

// Classifies numbers and dispatches each one to its category handler.
// Dispatch is an O(1) array lookup indexed by category.
class NumberProcessor {
public:
    explicit NumberProcessor(RandomNumberGenerator& rng);

    [[nodiscard]] NumberResult process(int number);

    // O(X) time overall: each number costs at most O(k log k) with k
    // bounded by 198, which is a constant.
    void processAll(std::span<const int> numbers, IResultSink& sink);

private:
    std::array<std::unique_ptr<ICategoryHandler>, kCategoryCount> handlers_;
};

// "The selected random numbers are: 12 311 222 32"
[[nodiscard]] std::string formatSelection(std::span<const int> numbers);

} // namespace numbers
