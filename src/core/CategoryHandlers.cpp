#include "CategoryHandlers.h"

#include "NumberClassifier.h"

#include <algorithm>
#include <format>
#include <iterator>
#include <span>
#include <vector>

namespace numbers {

namespace {

// Up to three digits plus a separating space.
constexpr std::size_t kMaxCharsPerListItem = 4;
constexpr std::size_t kFixedTextLength = 64;

void appendList(std::string& text, std::span<const int> values)
{
    for (const int value : values) {
        std::format_to(std::back_inserter(text), " {}", value);
    }
}

} // namespace

std::string OddNumberHandler::handle(int number)
{
    return std::format("{}: this is an odd number", number);
}

StartsWithOneHandler::StartsWithOneHandler(RandomNumberGenerator& rng) noexcept
    : rng_(rng)
{
}

std::string StartsWithOneHandler::handle(int number)
{
    std::vector<int> values = rng_.generate(static_cast<std::size_t>(number));

    std::string text;
    text.reserve(kFixedTextLength + 2 * kMaxCharsPerListItem * values.size());

    std::format_to(std::back_inserter(text), "{}:  starts with 1 [origin list: ", number);
    appendList(text, values);

    // Sort in place once the original order has been written out: this
    // avoids keeping a second copy of the list.
    std::ranges::sort(values);
    text += " Ordered list:";
    appendList(text, values);
    text += ']';

    return text;
}

std::string ThreeDigitsHandler::handle(int number)
{
    return std::format("{}: the digit's multiplications are equal to {}", number,
                       digitProduct(number));
}

std::string OtherNumberHandler::handle(int number)
{
    return std::format("{}: this number belongs to the others", number);
}

} // namespace numbers
