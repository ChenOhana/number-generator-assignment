// Level 1: select X random numbers, categorize them and print the result
// of each category's action to the console.

#include "CommandLine.h"
#include "ConsoleSink.h"
#include "NumberProcessor.h"
#include "RandomNumberGenerator.h"

#include <exception>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

namespace {

std::size_t promptForCount()
{
    std::cout << "How many random numbers should be selected? ";
    std::string line;
    std::getline(std::cin, line);
    return numbers::app::parseCount(line);
}

} // namespace

int main(int argc, char* argv[])
{
    std::ios::sync_with_stdio(false);

    try {
        const std::vector<std::string_view> args(argv + 1, argv + argc);
        const numbers::app::Options options = numbers::app::parseCommandLine(args);
        const std::size_t count = options.count ? *options.count : promptForCount();

        numbers::RandomNumberGenerator rng = options.seed
            ? numbers::RandomNumberGenerator(*options.seed)
            : numbers::RandomNumberGenerator();

        // 1. Generate the numbers.
        const std::vector<int> selected = rng.generate(count);

        // 2. Process them.
        numbers::NumberProcessor processor(rng);
        const std::vector<numbers::NumberResult> results = processor.processAll(selected);

        // 3. Send the output to the sink.
        numbers::app::ConsoleSink sink(std::cout);
        sink.publish(selected, results);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n'
                  << "Usage: NumberManager [count] [--seed <value>]\n";
        return 1;
    }
    return 0;
}
