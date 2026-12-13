#include "NumberClassifier.h"
#include "TestFramework.h"

#include <string>

using numbers::Category;

TEST_CASE(classify_matchesSpecExamples)
{
    CHECK(numbers::classify(12) == Category::StartsWithOne);
    CHECK(numbers::classify(311) == Category::Odd);
    CHECK(numbers::classify(222) == Category::ThreeDigits);
    CHECK(numbers::classify(32) == Category::Other);
}

TEST_CASE(classify_oddTakesPriorityOverOtherRules)
{
    CHECK(numbers::classify(1) == Category::Odd);
    CHECK(numbers::classify(15) == Category::Odd);  // Also starts with 1.
    CHECK(numbers::classify(999) == Category::Odd); // Also three digits.
}

TEST_CASE(classify_startsWithOneTakesPriorityOverThreeDigits)
{
    CHECK(numbers::classify(100) == Category::StartsWithOne);
    CHECK(numbers::classify(198) == Category::StartsWithOne);
}

// Cross-checks every number in range against a string-based reference.
TEST_CASE(classify_agreesWithReferenceForWholeRange)
{
    for (int number = numbers::kMinNumber; number <= numbers::kMaxNumber; ++number) {
        const std::string digits = std::to_string(number);
        const Category expected = number % 2 != 0     ? Category::Odd
                                  : digits[0] == '1'  ? Category::StartsWithOne
                                  : digits.size() == 3 ? Category::ThreeDigits
                                                       : Category::Other;
        CHECK(numbers::classify(number) == expected);
    }
}

TEST_CASE(digitProduct_multipliesAllDigits)
{
    CHECK_EQ(numbers::digitProduct(222), 8);
    CHECK_EQ(numbers::digitProduct(950), 0);
    CHECK_EQ(numbers::digitProduct(7), 7);
    CHECK_EQ(numbers::digitProduct(999), 729);
}
