#pragma once

#include "Category.h"

// All functions are O(1) in time and space: numbers are bounded to
// [kMinNumber, kMaxNumber], so the digit loops run at most three times.
namespace numbers {

inline constexpr int kMinNumber = 1;
inline constexpr int kMaxNumber = 999;

[[nodiscard]] constexpr int leadingDigit(int number) noexcept
{
    while (number >= 10) {
        number /= 10;
    }
    return number;
}

[[nodiscard]] constexpr int digitCount(int number) noexcept
{
    int count = 1;
    while (number >= 10) {
        number /= 10;
        ++count;
    }
    return count;
}

[[nodiscard]] constexpr int digitProduct(int number) noexcept
{
    int product = 1;
    do {
        product *= number % 10;
        number /= 10;
    } while (number > 0);
    return product;
}

// Rules are evaluated in the priority order defined by Category.
[[nodiscard]] constexpr Category classify(int number) noexcept
{
    if (number % 2 != 0) {
        return Category::Odd;
    }
    if (leadingDigit(number) == 1) {
        return Category::StartsWithOne;
    }
    if (digitCount(number) == 3) {
        return Category::ThreeDigits;
    }
    return Category::Other;
}

// Mapping examples from the specification, verified at compile time.
static_assert(classify(12) == Category::StartsWithOne);
static_assert(classify(311) == Category::Odd);
static_assert(classify(222) == Category::ThreeDigits);
static_assert(classify(32) == Category::Other);

} // namespace numbers
