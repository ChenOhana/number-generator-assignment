#include "NumberProcessor.h"

#include "NumberClassifier.h"

#include <format>
#include <iterator>

namespace numbers {

namespace {

constexpr std::size_t indexOf(Category category) noexcept
{
    return static_cast<std::size_t>(category) - 1;
}

} // namespace

NumberProcessor::NumberProcessor(RandomNumberGenerator& rng)
{
    handlers_[indexOf(Category::Odd)] = std::make_unique<OddNumberHandler>();
    handlers_[indexOf(Category::StartsWithOne)] = std::make_unique<StartsWithOneHandler>(rng);
    handlers_[indexOf(Category::ThreeDigits)] = std::make_unique<ThreeDigitsHandler>();
    handlers_[indexOf(Category::Other)] = std::make_unique<OtherNumberHandler>();
}

NumberResult NumberProcessor::process(int number)
{
    const Category category = classify(number);
    return {number, category, handlers_[indexOf(category)]->handle(number)};
}

std::vector<NumberResult> NumberProcessor::processAll(std::span<const int> numbers)
{
    std::vector<NumberResult> results;
    results.reserve(numbers.size());
    for (const int number : numbers) {
        results.push_back(process(number));
    }
    return results;
}

std::string formatSelection(std::span<const int> numbers)
{
    std::string text = "The selected random numbers are:";
    for (const int number : numbers) {
        std::format_to(std::back_inserter(text), " {}", number);
    }
    return text;
}

} // namespace numbers
