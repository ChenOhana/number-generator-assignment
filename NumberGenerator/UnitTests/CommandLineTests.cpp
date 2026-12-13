#include "CommandLine.h"
#include "TestFramework.h"

#include <stdexcept>
#include <string_view>
#include <vector>

using numbers::app::parseCommandLine;
using Args = std::vector<std::string_view>;

TEST_CASE(commandLine_parsesCountAndSeed)
{
    const auto options = parseCommandLine(Args{"4", "--seed", "42"});
    CHECK_EQ(*options.count, std::size_t{4});
    CHECK_EQ(*options.seed, 42u);
}

TEST_CASE(commandLine_allowsMissingCount)
{
    const auto options = parseCommandLine(Args{});
    CHECK(!options.count);
    CHECK(!options.seed);
}

TEST_CASE(commandLine_rejectsInvalidInput)
{
    CHECK_THROWS(parseCommandLine(Args{"0"}), std::invalid_argument);
    CHECK_THROWS(parseCommandLine(Args{"-3"}), std::invalid_argument);
    CHECK_THROWS(parseCommandLine(Args{"4x"}), std::invalid_argument);
    CHECK_THROWS(parseCommandLine(Args{"4", "5"}), std::invalid_argument);
    CHECK_THROWS(parseCommandLine(Args{"4", "--seed"}), std::invalid_argument);
    CHECK_THROWS(parseCommandLine(Args{"--seed", "abc"}), std::invalid_argument);
}
