#include "PipeClient.h"

#include "WinApiError.h"

#include <vector>

namespace numbers::ipc {

namespace {

UniqueHandle openPipe(const std::wstring& pipeName)
{
    // SECURITY_IDENTIFICATION: the server may identify this client but
    // cannot impersonate it.
    return UniqueHandle(::CreateFileW(pipeName.c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
                                      SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr));
}

} // namespace

PipeClient::PipeClient(const std::wstring& pipeName, DWORD timeoutMs)
    : pipe_(openPipe(pipeName))
{
    if (!pipe_.isValid() && ::GetLastError() == ERROR_PIPE_BUSY) {
        // The only pipe instance is taken: wait once for it to free up.
        if (!::WaitNamedPipeW(pipeName.c_str(), timeoutMs)) {
            throw WinApiError("WaitNamedPipeW");
        }
        pipe_ = openPipe(pipeName);
    }
    if (!pipe_.isValid()) {
        throw WinApiError("CreateFileW");
    }
}

void PipeClient::send(const ProcessMessage& message)
{
    const std::vector<std::byte> bytes = message.serialize();

    // A blocking byte-mode pipe normally writes everything at once; the
    // loop only guards against a partial write.
    std::size_t offset = 0;
    while (offset < bytes.size()) {
        DWORD written = 0;
        if (!::WriteFile(pipe_.get(), bytes.data() + offset,
                         static_cast<DWORD>(bytes.size() - offset), &written, nullptr)) {
            throw WinApiError("WriteFile");
        }
        offset += written;
    }
}

} // namespace numbers::ipc
