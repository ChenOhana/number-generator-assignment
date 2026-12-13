#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace numbers::ipc {

// Kinds of messages that can travel over the pipe. Adding a new kind
// means adding a value here and handling it in the receiver.
enum class MessageType : std::uint8_t {
    FinalOutput = 1, // The complete processed output of NumberManager.
};

// Wire format (little-endian, no padding):
//   [u8 type][u32 payload size][payload bytes]
inline constexpr std::size_t kHeaderSize = 5;

// Upper bound on a payload, checked before any allocation so a corrupt
// or hostile header cannot trigger a huge allocation.
inline constexpr std::uint32_t kMaxPayloadSize = 64u * 1024 * 1024;

struct MessageHeader {
    MessageType type;
    std::uint32_t payloadSize;
};

// A typed message sent between processes. Always valid: the constructor
// rejects payloads larger than kMaxPayloadSize.
class ProcessMessage {
public:
    ProcessMessage(MessageType type, std::string payload);

    [[nodiscard]] MessageType type() const noexcept { return type_; }
    [[nodiscard]] const std::string& payload() const noexcept { return payload_; }

    // Header and payload in one buffer, so a message is sent with a single
    // write. O(N) time and space, one allocation.
    [[nodiscard]] std::vector<std::byte> serialize() const;

    // Throws std::invalid_argument on an unknown type or oversized payload.
    [[nodiscard]] static MessageHeader parseHeader(std::span<const std::byte, kHeaderSize> bytes);

    // Parses one complete message (header + payload). Throws
    // std::invalid_argument if the buffer is not exactly one valid message.
    [[nodiscard]] static ProcessMessage deserialize(std::span<const std::byte> bytes);

private:
    MessageType type_;
    std::string payload_;
};

} // namespace numbers::ipc
