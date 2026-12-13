#include "CommandLine.h"

#include <charconv>
#include <stdexcept>
#include <string>

namespace numbers::app {

namespace {

template <typename T>
[[nodiscard]] std::optional<T> parseUnsigned(std::string_view text)
{
    T value{};
    const char* const end = text.data() + text.size();
    const auto [ptr, error] = std::from_chars(text.data(), end, value);
    if (error != std::errc{} || ptr != end) {
        return std::nullopt;
    }
    return value;
}

} // namespace

std::size_t parseCount(std::string_view text)
{
    const auto count = parseUnsigned<std::size_t>(text);
    if (!count || *count == 0 || *count > kMaxCount) {
        throw std::invalid_argument("count must be a whole number between 1 and " +
                                    std::to_string(kMaxCount));
    }
    return *count;
}

Options parseCommandLine(std::span<const std::string_view> args)
{
    Options options;
    for (std::size_t i = 0; i < args.size(); ++i) {
        const std::string_view arg = args[i];
        if (arg == "--seed") {
            if (i + 1 == args.size()) {
                throw std::invalid_argument("--seed requires a value");
            }
            options.seed = parseUnsigned<std::uint32_t>(args[++i]);
            if (!options.seed) {
                throw std::invalid_argument("seed must be a non-negative 32-bit number");
            }
        } else if (!options.count) {
            options.count = parseCount(arg);
        } else {
            throw std::invalid_argument("unexpected argument: " + std::string(arg));
        }
    }
    return options;
}

} // namespace numbers::app
