#pragma once

#include <cstddef>
#include <cstdint>

namespace numbers {

// Listed in priority order: a number belongs to the first category whose
// rule it satisfies, so every number has exactly one category.
enum class Category : std::uint8_t {
    Odd = 1,
    StartsWithOne = 2,
    ThreeDigits = 3,
    Other = 4,
};

inline constexpr std::size_t kCategoryCount = 4;

} // namespace numbers
