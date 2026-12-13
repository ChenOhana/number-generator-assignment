// Process 2: a standalone named pipe server. Waits for one client
// (NumberManager), receives its messages and prints the final output to
// stdout. Status and errors go to stderr, so stdout carries only the
// received output.

#include "PipeConfig.h"
#include "PipeServer.h"
#include "ProcessMessage.h"

#include <exception>
#include <iostream>

namespace {

constexpr int kExitSuccess = 0;
constexpr int kExitFailure = 1;

void handleMessage(const numbers::ipc::ProcessMessage& message)
{
    switch (message.type()) {
    case numbers::ipc::MessageType::FinalOutput:
        std::cout << message.payload();
        std::cout.flush();
        break;
    }
}

} // namespace

int main()
{
    std::ios::sync_with_stdio(false);

    try {
        numbers::ipc::PipeServer server(numbers::ipc::kPipeName);

        std::cerr << "Waiting for NumberManager to connect...\n";
        server.waitForClient();

        while (const auto message = server.receive()) {
            handleMessage(*message);
        }
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return kExitFailure;
    }
    return kExitSuccess;
}
