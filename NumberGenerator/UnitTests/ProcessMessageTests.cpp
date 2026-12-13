#include "ProcessMessage.h"
#include "TestFramework.h"

#include <array>
#include <stdexcept>
#include <string>
#include <vector>

using numbers::ipc::MessageType;
using numbers::ipc::ProcessMessage;

TEST_CASE(processMessage_serializesHeaderThenPayload)
{
    const std::vector<std::byte> bytes = ProcessMessage(MessageType::FinalOutput, "hi").serialize();

    const std::vector<std::byte> expected{std::byte{1}, std::byte{2}, std::byte{0}, std::byte{0},
                                          std::byte{0}, std::byte{'h'}, std::byte{'i'}};
    CHECK(bytes == expected);
}

TEST_CASE(processMessage_roundTripsThroughBytes)
{
    const std::string text = "The selected random numbers are: 32\n32: this number belongs to the others\n";
    const ProcessMessage original(MessageType::FinalOutput, text);

    const ProcessMessage copy = ProcessMessage::deserialize(original.serialize());
    CHECK(copy.type() == MessageType::FinalOutput);
    CHECK_EQ(copy.payload(), text);
}

TEST_CASE(processMessage_roundTripsEmptyPayload)
{
    const ProcessMessage copy =
        ProcessMessage::deserialize(ProcessMessage(MessageType::FinalOutput, "").serialize());
    CHECK(copy.payload().empty());
}

TEST_CASE(processMessage_rejectsUnknownType)
{
    const std::array<std::byte, numbers::ipc::kHeaderSize> header{std::byte{99}};
    CHECK_THROWS(ProcessMessage::parseHeader(header), std::invalid_argument);
}

TEST_CASE(processMessage_rejectsOversizedPayloadBeforeAllocating)
{
    // Type FinalOutput, payload size 0xFFFFFFFF.
    const std::array<std::byte, numbers::ipc::kHeaderSize> header{
        std::byte{1}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}, std::byte{0xFF}};
    CHECK_THROWS(ProcessMessage::parseHeader(header), std::invalid_argument);
}

TEST_CASE(processMessage_rejectsTruncatedOrPaddedBuffers)
{
    std::vector<std::byte> bytes = ProcessMessage(MessageType::FinalOutput, "abc").serialize();

    std::vector<std::byte> truncated(bytes.begin(), bytes.end() - 1);
    CHECK_THROWS(ProcessMessage::deserialize(truncated), std::invalid_argument);

    bytes.push_back(std::byte{0});
    CHECK_THROWS(ProcessMessage::deserialize(bytes), std::invalid_argument);

    const std::vector<std::byte> tooShort{std::byte{1}, std::byte{0}};
    CHECK_THROWS(ProcessMessage::deserialize(tooShort), std::invalid_argument);
}
