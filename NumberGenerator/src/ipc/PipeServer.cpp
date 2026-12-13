#include "PipeServer.h"

#include "PipeConfig.h"
#include "WinApiError.h"

#include <array>
#include <stdexcept>

namespace numbers::ipc {

PipeServer::PipeServer(const std::wstring& pipeName)
    // FILE_FLAG_FIRST_PIPE_INSTANCE: fail rather than join a pipe that
    // another process already created under our name.
    // PIPE_REJECT_REMOTE_CLIENTS: only local processes may connect.
    // One instance: a single client at a time.
    : pipe_(::CreateNamedPipeW(pipeName.c_str(), PIPE_ACCESS_INBOUND | FILE_FLAG_FIRST_PIPE_INSTANCE,
                               PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT |
                                   PIPE_REJECT_REMOTE_CLIENTS,
                               1, 0, kPipeBufferSize, 0, nullptr))
{
    if (!pipe_.isValid()) {
        throw WinApiError("CreateNamedPipeW");
    }
}

void PipeServer::waitForClient()
{
    // ERROR_PIPE_CONNECTED means the client connected before we started
    // waiting, which is a success.
    if (!::ConnectNamedPipe(pipe_.get(), nullptr) && ::GetLastError() != ERROR_PIPE_CONNECTED) {
        throw WinApiError("ConnectNamedPipe");
    }
}

std::optional<ProcessMessage> PipeServer::receive()
{
    std::array<std::byte, kHeaderSize> headerBytes{};
    if (!readExact(headerBytes)) {
        return std::nullopt;
    }
    const MessageHeader header = ProcessMessage::parseHeader(headerBytes);

    // Read straight into the string the message will own: one allocation.
    std::string payload(header.payloadSize, '\0');
    if (!readExact(std::as_writable_bytes(std::span(payload)))) {
        throw std::runtime_error("client disconnected in the middle of a message");
    }
    return ProcessMessage(header.type, std::move(payload));
}

bool PipeServer::readExact(std::span<std::byte> buffer)
{
    std::size_t offset = 0;
    while (offset < buffer.size()) {
        DWORD read = 0;
        if (!::ReadFile(pipe_.get(), buffer.data() + offset,
                        static_cast<DWORD>(buffer.size() - offset), &read, nullptr)) {
            if (::GetLastError() != ERROR_BROKEN_PIPE) {
                throw WinApiError("ReadFile");
            }
            if (offset == 0) {
                return false;
            }
            throw std::runtime_error("client disconnected in the middle of a message");
        }
        offset += read;
    }
    return true;
}

} // namespace numbers::ipc
