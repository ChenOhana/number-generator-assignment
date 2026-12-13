#pragma once

#include <Windows.h>

#include <stdexcept>
#include <string_view>

namespace numbers::ipc {

// A failed Win32 call: carries the error code and the system's
// description of it, e.g. "CreateFileW failed (2): The system cannot
// find the file specified."
class WinApiError : public std::runtime_error {
public:
    explicit WinApiError(std::string_view operation, DWORD code = ::GetLastError());

    [[nodiscard]] DWORD code() const noexcept { return code_; }

private:
    DWORD code_;
};

} // namespace numbers::ipc
