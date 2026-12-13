#pragma once

#include "IResultSink.h"
#include "NumberProcessor.h"

#include <ostream>

namespace numbers::app {

// Writes results to a stream, one line each. Uses '\n' rather than
// std::endl to avoid forcing a flush per line.
class ConsoleSink final : public IResultSink {
public:
    explicit ConsoleSink(std::ostream& out) noexcept : out_(out) {}

    void onSelection(std::span<const int> numbers) override
    {
        out_ << formatSelection(numbers) << '\n';
    }

    void onResult(const NumberResult& result) override
    {
        out_ << result.text << '\n';
    }

private:
    std::ostream& out_;
};

} // namespace numbers::app
