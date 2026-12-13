// Process 1: select X random numbers, categorize them, print the result of
// each category's action to the console (Level 1) and send the same output
// to the pipe server (Level 2).

#include "CommandLine.h"
#include "ConsoleSink.h"
#include "NumberProcessor.h"
#include "PipeConfig.h"
#include "PipeSink.h"
#include "RandomNumberGenerator.h"

#include <exception>
#include <iostream>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr int kExitSuccess = 0;
constexpr int kExitInvalidInput = 1;
constexpr int kExitPipeUnavailable = 2;

std::size_t promptForCount()
{
    std::cout << "How many random numbers should be selected? ";
    std::string line;
    std::getline(std::cin, line);
    return numbers::app::parseCount(line);
}

// The console output is already printed, so a missing pipe server is
// reported as a warning rather than an error.
bool sendToPipeServer(std::span<const int> selected,
                      std::span<const numbers::NumberResult> results)
{
    try {
        numbers::app::PipeSink pipeSink(numbers::ipc::kPipeName);
        pipeSink.publish(selected, results);
        return true;
    } catch (const std::exception& error) {
        std::cerr << "Warning: could not send the output to the pipe server: " << error.what()
                  << '\n';
        return false;
    }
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

        // 3. Print the output to the console.
        numbers::app::ConsoleSink consoleSink(std::cout);
        consoleSink.publish(selected, results);
        std::cout.flush();

        // 4. Send the same output to the pipe server.
        if (!sendToPipeServer(selected, results)) {
            return kExitPipeUnavailable;
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n'
                  << "Usage: NumberManager [count] [--seed <value>]\n";
        return kExitInvalidInput;
    }
    return kExitSuccess;
}
