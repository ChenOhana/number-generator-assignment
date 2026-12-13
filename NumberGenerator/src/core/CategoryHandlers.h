#pragma once

#include "RandomNumberGenerator.h"

#include <string>

namespace numbers {

// Strategy interface: each category owns the action performed on its
// numbers. Handlers return text instead of printing, so the same logic
// can feed the console (Level 1) or a pipe (Level 2).
class ICategoryHandler {
public:
    virtual ~ICategoryHandler() = default;
    [[nodiscard]] virtual std::string handle(int number) = 0;
};

// O(1) time and space.
class OddNumberHandler final : public ICategoryHandler {
public:
    [[nodiscard]] std::string handle(int number) override;
};

// Generates `number` random values, prints them as drawn and sorted.
// O(k log k) time and O(k) space, where k = number (at most 198, since
// only even numbers starting with 1 reach this handler).
class StartsWithOneHandler final : public ICategoryHandler {
public:
    explicit StartsWithOneHandler(RandomNumberGenerator& rng) noexcept;
    [[nodiscard]] std::string handle(int number) override;

private:
    RandomNumberGenerator& rng_;
};

// O(1) time and space.
class ThreeDigitsHandler final : public ICategoryHandler {
public:
    [[nodiscard]] std::string handle(int number) override;
};

// O(1) time and space.
class OtherNumberHandler final : public ICategoryHandler {
public:
    [[nodiscard]] std::string handle(int number) override;
};

} // namespace numbers
