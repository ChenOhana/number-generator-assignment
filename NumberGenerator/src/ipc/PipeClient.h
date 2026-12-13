#pragma once

#include "PipeConfig.h"
#include "ProcessMessage.h"
#include "UniqueHandle.h"

#include <string>

namespace numbers::ipc {

// Write end of a named pipe. Connects on construction and disconnects
// when destroyed; data already sent stays readable by the server.
class PipeClient {
public:
    // Throws WinApiError if the server is not running, or is still busy
    // after timeoutMs.
    explicit PipeClient(const std::wstring& pipeName, DWORD timeoutMs = kConnectTimeoutMs);

    // Sends header and payload with a single WriteFile call.
    void send(const ProcessMessage& message);

private:
    UniqueHandle pipe_;
};

} // namespace numbers::ipc
