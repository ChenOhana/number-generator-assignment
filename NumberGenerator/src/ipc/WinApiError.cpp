#include "WinApiError.h"

#include <array>
#include <format>
#include <string>

namespace numbers::ipc {

namespace {

std::string describe(std::string_view operation, DWORD code)
{
    std::array<char, 512> buffer{};
    DWORD length = ::FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                                    nullptr, code, 0, buffer.data(),
                                    static_cast<DWORD>(buffer.size()), nullptr);
    // System messages end with "\r\n"; drop it.
    while (length > 0 && (buffer[length - 1] == '\n' || buffer[length - 1] == '\r')) {
        --length;
    }
    return std::format("{} failed ({}): {}", operation, code,
                       std::string_view(buffer.data(), length));
}

} // namespace

WinApiError::WinApiError(std::string_view operation, DWORD code)
    : std::runtime_error(describe(operation, code))
    , code_(code)
{
}

} // namespace numbers::ipc
