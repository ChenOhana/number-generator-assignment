#include "ProcessMessage.h"

#include <cstring>
#include <stdexcept>

namespace numbers::ipc {

namespace {

[[nodiscard]] bool isKnownType(std::uint8_t value) noexcept
{
    switch (static_cast<MessageType>(value)) {
    case MessageType::FinalOutput:
        return true;
    }
    return false;
}

void writeUint32(std::byte* out, std::uint32_t value) noexcept
{
    for (int i = 0; i < 4; ++i) {
        out[i] = static_cast<std::byte>((value >> (8 * i)) & 0xFF);
    }
}

[[nodiscard]] std::uint32_t readUint32(const std::byte* in) noexcept
{
    std::uint32_t value = 0;
    for (int i = 0; i < 4; ++i) {
        value |= static_cast<std::uint32_t>(in[i]) << (8 * i);
    }
    return value;
}

} // namespace

ProcessMessage::ProcessMessage(MessageType type, std::string payload)
    : type_(type)
    , payload_(std::move(payload))
{
    if (payload_.size() > kMaxPayloadSize) {
        throw std::length_error("message payload exceeds the maximum size");
    }
}

std::vector<std::byte> ProcessMessage::serialize() const
{
    std::vector<std::byte> bytes(kHeaderSize + payload_.size());
    bytes[0] = static_cast<std::byte>(type_);
    writeUint32(&bytes[1], static_cast<std::uint32_t>(payload_.size()));
    std::memcpy(bytes.data() + kHeaderSize, payload_.data(), payload_.size());
    return bytes;
}

MessageHeader ProcessMessage::parseHeader(std::span<const std::byte, kHeaderSize> bytes)
{
    const auto rawType = static_cast<std::uint8_t>(bytes[0]);
    if (!isKnownType(rawType)) {
        throw std::invalid_argument("unknown message type " + std::to_string(rawType));
    }
    const std::uint32_t payloadSize = readUint32(&bytes[1]);
    if (payloadSize > kMaxPayloadSize) {
        throw std::invalid_argument("message payload exceeds the maximum size");
    }
    return {static_cast<MessageType>(rawType), payloadSize};
}

ProcessMessage ProcessMessage::deserialize(std::span<const std::byte> bytes)
{
    if (bytes.size() < kHeaderSize) {
        throw std::invalid_argument("buffer is shorter than a message header");
    }
    const MessageHeader header = parseHeader(bytes.first<kHeaderSize>());
    if (bytes.size() - kHeaderSize != header.payloadSize) {
        throw std::invalid_argument("buffer size does not match the payload size");
    }
    const auto* payload = reinterpret_cast<const char*>(bytes.data() + kHeaderSize);
    return {header.type, std::string(payload, header.payloadSize)};
}

} // namespace numbers::ipc
