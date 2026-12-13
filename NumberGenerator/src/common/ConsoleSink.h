#pragma once

#include "IResultSink.h"
#include "OutputFormatter.h"

#include <ostream>

namespace numbers::app {

// Writes the complete output to a stream in a single write.
class ConsoleSink final : public IResultSink {
public:
    explicit ConsoleSink(std::ostream& out) noexcept : out_(out) {}

    void publish(std::span<const int> selected, std::span<const NumberResult> results) override
    {
        out_ << formatOutput(selected, results);
    }

private:
    std::ostream& out_;
};

} // namespace numbers::app
