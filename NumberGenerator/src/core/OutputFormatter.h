#pragma once

#include "NumberResult.h"

#include <span>
#include <string>

namespace numbers {

// "The selected random numbers are: 12 311 222 32"
[[nodiscard]] std::string formatSelection(std::span<const int> numbers);

// The complete program output: the selection line followed by one line
// per result, each terminated by '\n'. Every sink publishes this text, so
// the console and the pipe always show exactly the same output.
// O(total length) time, one allocation of the exact final size.
[[nodiscard]] std::string formatOutput(std::span<const int> selected,
                                       std::span<const NumberResult> results);

} // namespace numbers
