#pragma once

#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

namespace numbers {

// Produces uniformly distributed numbers in [kMinNumber, kMaxNumber].
// A fixed seed makes runs reproducible (used by tests and demos).
class RandomNumberGenerator {
public:
    RandomNumberGenerator();
    explicit RandomNumberGenerator(std::uint32_t seed);

    [[nodiscard]] int next();

    // O(count) time and space.
    [[nodiscard]] std::vector<int> generate(std::size_t count);

private:
    std::mt19937 engine_;
    std::uniform_int_distribution<int> distribution_;
};

} // namespace numbers
