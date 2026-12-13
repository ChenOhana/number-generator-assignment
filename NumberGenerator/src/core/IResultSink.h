#pragma once

#include "NumberResult.h"

#include <span>

namespace numbers {

// Destination for the processing output (console, pipe, ...).
class IResultSink {
public:
    virtual ~IResultSink() = default;

    virtual void publish(std::span<const int> selected, std::span<const NumberResult> results) = 0;
};

} // namespace numbers
