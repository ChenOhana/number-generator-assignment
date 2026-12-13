#include "CategoryHandlers.h"
#include "ConsoleSink.h"
#include "NumberClassifier.h"
#include "NumberProcessor.h"
#include "OutputFormatter.h"
#include "TestFramework.h"

#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<int> parseNumbers(const std::string& text)
{
    std::istringstream stream(text);
    std::vector<int> values;
    for (int value = 0; stream >> value;) {
        values.push_back(value);
    }
    return values;
}

} // namespace

TEST_CASE(oddHandler_formatsMessage)
{
    CHECK_EQ(numbers::OddNumberHandler{}.handle(311), std::string("311: this is an odd number"));
}

TEST_CASE(threeDigitsHandler_formatsDigitProduct)
{
    CHECK_EQ(numbers::ThreeDigitsHandler{}.handle(222),
             std::string("222: the digit's multiplications are equal to 8"));
}

TEST_CASE(otherHandler_formatsMessage)
{
    CHECK_EQ(numbers::OtherNumberHandler{}.handle(32),
             std::string("32: this number belongs to the others"));
}

TEST_CASE(startsWithOneHandler_printsOriginalAndSortedLists)
{
    numbers::RandomNumberGenerator rng(7);
    const std::string text = numbers::StartsWithOneHandler{rng}.handle(12);

    const std::string prefix = "12:  starts with 1 [origin list:  ";
    const std::string separator = " Ordered list: ";
    CHECK(text.starts_with(prefix));
    CHECK(text.ends_with("]"));
    const std::size_t separatorPos = text.find(separator);
    CHECK(separatorPos != std::string::npos);

    const std::vector<int> origin =
        parseNumbers(text.substr(prefix.size(), separatorPos - prefix.size()));
    const std::size_t orderedStart = separatorPos + separator.size();
    std::vector<int> ordered =
        parseNumbers(text.substr(orderedStart, text.size() - 1 - orderedStart));

    CHECK_EQ(origin.size(), std::size_t{12});
    CHECK(std::ranges::is_sorted(ordered));
    CHECK(std::ranges::all_of(origin, [](int v) {
        return v >= numbers::kMinNumber && v <= numbers::kMaxNumber;
    }));

    std::vector<int> expected = origin;
    std::ranges::sort(expected);
    CHECK(ordered == expected);
}

TEST_CASE(processor_handlesSpecExample)
{
    numbers::RandomNumberGenerator rng(1);
    numbers::NumberProcessor processor(rng);
    const std::vector<int> selected{12, 311, 222, 32};
    const std::vector<numbers::NumberResult> results = processor.processAll(selected);

    CHECK_EQ(results.size(), std::size_t{4});
    CHECK(results[0].category == numbers::Category::StartsWithOne);
    CHECK(results[0].text.starts_with("12:  starts with 1 [origin list: "));
    CHECK_EQ(results[1].text, std::string("311: this is an odd number"));
    CHECK_EQ(results[2].text,
             std::string("222: the digit's multiplications are equal to 8"));
    CHECK_EQ(results[3].text, std::string("32: this number belongs to the others"));
}

TEST_CASE(randomGenerator_staysInRangeAndIsReproducible)
{
    numbers::RandomNumberGenerator first(123);
    numbers::RandomNumberGenerator second(123);
    const std::vector<int> a = first.generate(10'000);
    const std::vector<int> b = second.generate(10'000);

    CHECK(a == b);
    CHECK_EQ(*std::ranges::min_element(a), numbers::kMinNumber);
    CHECK_EQ(*std::ranges::max_element(a), numbers::kMaxNumber);
}

TEST_CASE(formatSelection_listsAllNumbers)
{
    const std::vector<int> selected{12, 311, 222, 32};
    CHECK_EQ(numbers::formatSelection(selected),
             std::string("The selected random numbers are: 12 311 222 32"));
}

TEST_CASE(consoleSink_printsSelectionThenOneLinePerResult)
{
    const std::vector<int> selected{311, 32};
    const std::vector<numbers::NumberResult> results{
        {311, numbers::Category::Odd, "311: this is an odd number"},
        {32, numbers::Category::Other, "32: this number belongs to the others"},
    };

    std::ostringstream out;
    numbers::app::ConsoleSink sink(out);
    sink.publish(selected, results);

    CHECK_EQ(out.str(), std::string("The selected random numbers are: 311 32\n"
                                    "311: this is an odd number\n"
                                    "32: this number belongs to the others\n"));
}

TEST_CASE(formatOutput_matchesConsoleOutputExactly)
{
    const std::vector<int> selected{311, 32};
    const std::vector<numbers::NumberResult> results{
        {311, numbers::Category::Odd, "311: this is an odd number"},
        {32, numbers::Category::Other, "32: this number belongs to the others"},
    };

    const std::string output = numbers::formatOutput(selected, results);
    CHECK_EQ(output, std::string("The selected random numbers are: 311 32\n"
                                 "311: this is an odd number\n"
                                 "32: this number belongs to the others\n"));
}
