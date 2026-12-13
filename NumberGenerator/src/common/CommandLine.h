#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <string_view>

namespace numbers::app {

inline constexpr std::size_t kMaxCount = 1'000'000;

struct Options {
    std::optional<std::size_t> count;  // Missing: ask the user.
    std::optional<std::uint32_t> seed; // Missing: non-deterministic run.
};

// Usage: <program> [count] [--seed <value>]
// Throws std::invalid_argument with a user-facing message on bad input.
[[nodiscard]] Options parseCommandLine(std::span<const std::string_view> args);

// Parses a count in [1, kMaxCount]; throws std::invalid_argument otherwise.
[[nodiscard]] std::size_t parseCount(std::string_view text);

} // namespace numbers::app
