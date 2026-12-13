#pragma once

#include "IResultSink.h"
#include "OutputFormatter.h"
#include "PipeClient.h"
#include "ProcessMessage.h"

#include <string>

namespace numbers::app {

// Sends the complete output to the pipe server as one FinalOutput
// message. Connects on construction; throws ipc::WinApiError if the
// server is not available.
class PipeSink final : public IResultSink {
public:
    explicit PipeSink(const std::wstring& pipeName) : client_(pipeName) {}

    void publish(std::span<const int> selected, std::span<const NumberResult> results) override
    {
        client_.send(ipc::ProcessMessage(ipc::MessageType::FinalOutput,
                                         formatOutput(selected, results)));
    }

private:
    ipc::PipeClient client_;
};

} // namespace numbers::app
