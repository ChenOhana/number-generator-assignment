#include "PipeClient.h"
#include "PipeServer.h"
#include "PipeSink.h"
#include "TestFramework.h"
#include "WinApiError.h"

#include <string>
#include <vector>

using numbers::ipc::MessageType;
using numbers::ipc::PipeClient;
using numbers::ipc::PipeServer;
using numbers::ipc::ProcessMessage;
using numbers::ipc::WinApiError;

namespace {

// A per-process name so tests never collide with a running PipeServer.
std::wstring testPipeName()
{
    return L"\\\\.\\pipe\\NumberGeneratorTest-" + std::to_wstring(::GetCurrentProcessId());
}

} // namespace

TEST_CASE(pipe_deliversMessagesInOrderThenReportsDisconnect)
{
    PipeServer server(testPipeName());
    {
        PipeClient client(testPipeName());
        server.waitForClient();
        client.send(ProcessMessage(MessageType::FinalOutput, "first\n"));
        client.send(ProcessMessage(MessageType::FinalOutput, "second\n"));
    } // The client disconnects; its data must still be readable.

    const auto first = server.receive();
    const auto second = server.receive();
    CHECK(first.has_value() && first->payload() == "first\n");
    CHECK(second.has_value() && second->payload() == "second\n");
    CHECK(!server.receive().has_value());
}

TEST_CASE(pipe_clientFailsWhenNoServerIsRunning)
{
    CHECK_THROWS(PipeClient(L"\\\\.\\pipe\\NumberGeneratorTest-no-server"), WinApiError);
}

TEST_CASE(pipe_secondServerWithSameNameIsRejected)
{
    PipeServer first(testPipeName());
    CHECK_THROWS(PipeServer(testPipeName()), WinApiError);
}

TEST_CASE(pipeSink_sendsTheSameTextAsTheConsole)
{
    const std::vector<int> selected{311};
    const std::vector<numbers::NumberResult> results{
        {311, numbers::Category::Odd, "311: this is an odd number"}};

    PipeServer server(testPipeName());
    {
        numbers::app::PipeSink sink(testPipeName());
        server.waitForClient();
        sink.publish(selected, results);
    }

    const auto message = server.receive();
    CHECK(message.has_value());
    CHECK(message->type() == MessageType::FinalOutput);
    CHECK_EQ(message->payload(), numbers::formatOutput(selected, results));
}
