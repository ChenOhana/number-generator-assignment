#include "OutputFormatter.h"

#include <format>
#include <iterator>

namespace numbers {

std::string formatSelection(std::span<const int> numbers)
{
    std::string text = "The selected random numbers are:";
    for (const int number : numbers) {
        std::format_to(std::back_inserter(text), " {}", number);
    }
    return text;
}

std::string formatOutput(std::span<const int> selected, std::span<const NumberResult> results)
{
    const std::string selection = formatSelection(selected);

    std::size_t totalLength = selection.size() + 1;
    for (const NumberResult& result : results) {
        totalLength += result.text.size() + 1;
    }

    std::string output;
    output.reserve(totalLength);
    output += selection;
    output += '\n';
    for (const NumberResult& result : results) {
        output += result.text;
        output += '\n';
    }
    return output;
}

} // namespace numbers
