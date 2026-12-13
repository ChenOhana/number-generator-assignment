#pragma once

#include "ProcessMessage.h"
#include "UniqueHandle.h"

#include <optional>
#include <span>
#include <string>

namespace numbers::ipc {

// Read end of a named pipe that serves a single client.
class PipeServer {
public:
    // Creates the pipe. Throws WinApiError if it cannot be created, for
    // example because another server already owns the name.
    explicit PipeServer(const std::wstring& pipeName);

    // Blocks until a client connects.
    void waitForClient();

    // Reads the next message. Returns std::nullopt when the client
    // disconnects cleanly between messages; throws if it disconnects in
    // the middle of one or sends an invalid header.
    [[nodiscard]] std::optional<ProcessMessage> receive();

private:
    // Fills the whole buffer. Returns false if the client disconnected
    // before the first byte; throws if it disconnected part way through.
    bool readExact(std::span<std::byte> buffer);

    UniqueHandle pipe_;
};

} // namespace numbers::ipc
