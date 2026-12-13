#pragma once

#include "IResultSink.h"
#include "NumberProcessor.h"

#include <ostream>

namespace numbers::app {

// Writes the selection and each result to a stream, one line each. Uses
// '\n' rather than std::endl to avoid forcing a flush per line.
class ConsoleSink final : public IResultSink {
public:
    explicit ConsoleSink(std::ostream& out) noexcept : out_(out) {}

    void publish(std::span<const int> selected, std::span<const NumberResult> results) override
    {
        out_ << formatSelection(selected) << '\n';
        for (const NumberResult& result : results) {
            out_ << result.text << '\n';
        }
    }

private:
    std::ostream& out_;
};

} // namespace numbers::app
