#pragma once

#include <Windows.h>

namespace numbers::ipc {

// The well-known pipe shared by NumberManager (client) and PipeServer.
inline constexpr const wchar_t* kPipeName = L"\\\\.\\pipe\\NumberGenerator";

// Kernel buffer for the pipe. The largest realistic message (a few KB per
// "starts with 1" line) fits, so writes rarely have to wait for the reader.
inline constexpr DWORD kPipeBufferSize = 64 * 1024;

// How long the client waits for a busy server before giving up.
inline constexpr DWORD kConnectTimeoutMs = 5000;

} // namespace numbers::ipc
