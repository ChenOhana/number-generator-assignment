# Number Generator

A C++20 console application that selects random numbers, assigns each one to a
category, and runs that category's action. It is built step by step in three levels:

| Level | Goal | Status |
|---|---|---|
| 1 | Categorize random numbers and print the results to the console | ✅ Done |
| 2 | Two processes: **NumberManager** sends its output over a **named pipe** as a `ProcessMessage`, and **PipeServer** receives it and prints it | ✅ Done |
| 3 | An **IAT hook** that intercepts each `ProcessMessage` written to the pipe, prints it, and forwards it unchanged | 📋 Designed, not implemented (see [Level 3](#level-3-iat-hook-design)) |

The code was written with three goals in mind: **design**, **readability** and **performance**.

---

## The rules

The program picks **X** random numbers between **1 and 999**. Each number gets
**exactly one** category: the rules are checked in the order below and the first
match wins.

| # | Category | Action | Example output |
|---|---|---|---|
| 1 | Odd number | Say that it is odd | `311: this is an odd number` |
| 2 | First digit is 1 | Generate *N* random numbers (N = the number itself), then print them as drawn and sorted | `12:  starts with 1 [origin list:  1 5 4 ... Ordered list: 1 2 3 ...]` |
| 3 | Has three digits | Print the product of its digits | `222: the digit's multiplications are equal to 8` |
| 4 | Anything else | Say that it belongs to the others | `32: this number belongs to the others` |

Example run with the numbers `12 311 222 32`:

```
The selected random numbers are: 12 311 222 32
12:  starts with 1 [origin list:  1 5 4 8 3 2 12 55 66 446 215 14 Ordered list: 1 2 3 4 5 8 12 14 55 66 215 446]
311: this is an odd number
222: the digit's multiplications are equal to 8
32: this number belongs to the others
```

---

## Building and running

**Requirements:** Visual Studio 2026 with the *Desktop development with C++* workload
(MSVC toolset **v145**, Windows 10/11 SDK).

### In Visual Studio

1. Open `NumberGenerator/NumberGenerator.sln`.
2. Choose the `Release | x64` configuration and build with **Ctrl+Shift+B**.
   The unit tests run automatically after every build, so a failing test fails the build.
3. To run both processes from the IDE, start them one after the other:
   - Right-click **PipeServer** → *Debug → Start New Instance*. It waits for a client.
   - Right-click **NumberManager** → *Debug → Start New Instance*.
   - Pass arguments to NumberManager under *Project → Properties → Debugging →
     Command Arguments*, for example `4 --seed 42`.

### From the command line

```powershell
cd NumberGenerator
& "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" `
    NumberGenerator.sln /m /p:Configuration=Release /p:Platform=x64
```

**Level 1 only:** run NumberManager by itself.

```powershell
.\bin\x64\Release\NumberManager.exe 4              # select 4 random numbers
.\bin\x64\Release\NumberManager.exe 4 --seed 42    # same output on every run
.\bin\x64\Release\NumberManager.exe                # asks how many numbers to select
```

Without a PipeServer running, it still prints everything, then shows a warning and
exits with code `2`.

**Level 2:** run the two processes in two terminals.

```powershell
# Terminal 1: Process 2, waits for one client
.\bin\x64\Release\PipeServer.exe

# Terminal 2: Process 1, prints its output and also sends it to the server
.\bin\x64\Release\NumberManager.exe 4 --seed 42
```

PipeServer prints exactly the same text NumberManager printed, then exits.

**Tests:**

```powershell
.\bin\x64\Release\UnitTests.exe
```

### Command line

```
NumberManager [count] [--seed <value>]
PipeServer
```

| Argument | Meaning |
|---|---|
| `count` | How many random numbers to select (1 – 1,000,000). If you leave it out, the program asks for it. |
| `--seed <value>` | Seed for the random generator. The same seed always gives the same output, which helps with demos and debugging. |

| Program | Exit code | Meaning |
|---|---|---|
| NumberManager | `0` | Output printed and sent to the pipe server |
| NumberManager | `1` | Invalid input, such as `abc`, `0`, `4x` or a missing seed value (an error and a usage line are printed) |
| NumberManager | `2` | Output printed, but the pipe server was not available |
| PipeServer | `0` | Client served |
| PipeServer | `1` | Pipe error, such as another server already running |

---

## Project structure

```
.
├── README.md
└── NumberGenerator/
    ├── NumberGenerator.sln         Solution: one project per executable
    ├── Common.props                Compiler settings and include paths shared by all projects
    ├── Directory.Build.props       Defines $(SolutionRoot) for every project
    │
    ├── NumberManager/              ▶ Executable, Process 1 (pipe client)
    │   ├── NumberManager.vcxproj
    │   └── main.cpp                Generate → process → print → send to pipe
    │
    ├── PipeServer/                 ▶ Executable, Process 2 (pipe server)
    │   ├── PipeServer.vcxproj
    │   └── main.cpp                Wait for one client → receive messages → print
    │
    ├── UnitTests/                  ▶ Executable: the test suite (runs after each build)
    │   ├── UnitTests.vcxproj
    │   ├── TestFramework.h         Small test framework with no outside dependencies
    │   ├── TestMain.cpp
    │   ├── ClassifierTests.cpp
    │   ├── HandlerTests.cpp
    │   ├── CommandLineTests.cpp
    │   ├── ProcessMessageTests.cpp
    │   └── PipeTests.cpp           Real Win32 pipe, server and client in one process
    │
    └── src/                        Shared source code (no projects of its own)
        ├── core/                   Logic only, no I/O
        │   ├── Category.h              Category enum, in priority order
        │   ├── NumberClassifier.h      constexpr classify() and digit helpers
        │   ├── CategoryHandlers.h/.cpp One strategy class per category
        │   ├── NumberProcessor.h/.cpp  Classifies numbers, calls their handlers, returns results
        │   ├── NumberResult.h          Result of one number: number, category, text
        │   ├── OutputFormatter.h/.cpp  Builds the output text that every sink publishes
        │   ├── IResultSink.h           Where results go
        │   └── RandomNumberGenerator.h/.cpp  Seedable random numbers in 1..999
        ├── common/                 Helpers shared by the executables
        │   ├── CommandLine.h/.cpp      Checks and parses the arguments
        │   ├── ConsoleSink.h           IResultSink that writes to a stream
        │   └── PipeSink.h              IResultSink that sends a ProcessMessage over the pipe
        └── ipc/                    Communication between processes (Win32)
            ├── ProcessMessage.h/.cpp   Typed message and its binary format
            ├── PipeClient.h/.cpp       Write end of the named pipe
            ├── PipeServer.h/.cpp       Read end of the named pipe
            ├── PipeConfig.h            Pipe name, buffer size, connect timeout
            ├── UniqueHandle.h          RAII owner of a Win32 HANDLE
            └── WinApiError.h/.cpp      Exception carrying GetLastError() and its description
```

Each executable project compiles the shared files it needs from `src/`. In Solution
Explorer they appear under **core**, **common** and **ipc** folders.

---

## Design

### Process 1: NumberManager

```
main.cpp runs four separate steps:

  1. Generate   RandomNumberGenerator::generate(X)    ──► selected numbers
                                                             │
  2. Process    NumberProcessor::processAll(selected) ◄──────┘
                   │  classify(n) ──► Category
                   │  handlers_[category]->handle(n)     (O(1) array lookup)
                   ▼
                std::vector<NumberResult> { number, category, text }
                                                             │
  3. Print      ConsoleSink::publish(selected, results) ◄────┤
  4. Send       PipeSink::publish(selected, results)    ◄────┘
                   │  formatOutput() ──► ProcessMessage(FinalOutput, text)
                   ▼
                PipeClient::send ──► one WriteFile ──► \\.\pipe\NumberGenerator
```

### Process 2: PipeServer

```
CreateNamedPipeW ──► ConnectNamedPipe (one client)
       │
       ▼
  loop: receive() ── read 5-byte header ── validate ── read payload
       │                                                    │
       │   client disconnected ◄── no more messages          ▼
       ▼                                          handleMessage(): switch on type
     exit                                         FinalOutput ──► print to stdout
```

### `ProcessMessage` wire format

```
┌──────────┬────────────────────────────┬─────────────────────┐
│ type: u8 │ payload size: u32 (LE)     │ payload bytes       │
└──────────┴────────────────────────────┴─────────────────────┘
   1 byte            4 bytes               payload size bytes
```

- **One message type for now:** `FinalOutput`, the complete text NumberManager prints.
  Adding a type means adding one enum value and one `case` in PipeServer.
- **Fields are encoded byte by byte**, not by copying a struct, so padding and memory
  layout never end up on the wire.
- **The pipe is a byte stream**, so the size header is what tells the server where a
  message ends.

### Main decisions

- **Classification is a pure `constexpr` function.**
  - `classify()` has no state and no side effects. The rules are checked in the
    order given by `Category`, so each number gets exactly one category.
  - The examples from the spec are checked with `static_assert`, so a broken rule
    fails the build.
- **One strategy class per category.**
  - Each action lives in its own `ICategoryHandler`, so changing or adding a category
    touches one class plus one line in `NumberProcessor`.
  - The processor finds the handler with a fixed-size array indexed by category:
    no `switch`, no map, O(1).
- **Generating, processing and publishing are separate steps.**
  - `NumberProcessor::processAll` only computes results and returns them as a
    `std::vector<NumberResult>`. It knows nothing about sinks or I/O.
  - `main` then hands the numbers and the results to each `IResultSink`.
  - Level 2 only added a new sink, `PipeSink`. Nothing in `src/core` changed.
- **The console and the pipe always show the same text.** Both sinks call one function,
  `formatOutput()`, so their output can't drift apart. The end-to-end run checks this
  byte for byte.
- **Resources are released automatically.**
  - Every Win32 handle is owned by a `UniqueHandle`, so none can leak, even when an
    exception is thrown.
  - Win32 failures become a `WinApiError` that includes the system's own error
    description.
- **The pipe is created defensively.**

  | Setting | Why |
  |---|---|
  | `FILE_FLAG_FIRST_PIPE_INSTANCE` | Fail rather than join a pipe that another process already created under our name |
  | `PIPE_REJECT_REMOTE_CLIENTS` | Only processes on this machine can connect |
  | One pipe instance | Only one client is supported |
  | Client opens with `SECURITY_IDENTIFICATION` | The server can identify the client but can't impersonate it |
  | Header checked before any allocation | An unknown type or a payload over 64 MiB is rejected, so bad data can't trigger a huge allocation |

- **Random numbers can be injected and seeded.** Handlers that need random numbers
  receive a `RandomNumberGenerator&`, which makes the output repeatable in tests and
  with `--seed`.
- **Input is checked before it is used.**
  - Arguments are parsed with `std::from_chars`.
  - Values that are malformed, negative or too large are rejected with a clear
    message instead of being silently truncated.
- **Strict compiler settings.** All projects build with `/W4 /WX /permissive- /sdl`,
  set once in `Common.props`.

---

## Performance

Numbers are limited to `1..999`, so every digit loop runs at most three times.

### Level 1: processing

| Operation | Time | Space | Notes |
|---|---|---|---|
| `classify`, `leadingDigit`, `digitCount`, `digitProduct` | O(1) | O(1) | At most 3 loop iterations |
| Finding the handler | O(1) | O(1) | Array indexed by category |
| Odd / three digits / other handlers | O(1) | O(1) | One formatted string |
| "Starts with 1" handler | O(k log k) | O(k) | k = the number itself, **at most 198** (see below) |
| Selecting X numbers | O(X) | O(X) | `reserve` up front, so the vector is allocated once |
| Processing X numbers | O(X) | O(X) | Results kept in a vector reserved up front; each text has a fixed upper size |
| `formatOutput` | O(X) | O(X) | Exact final length computed first: one allocation |
| **Whole run** | **O(X)** | **O(X)** | The cost per number has a fixed upper limit |

**Why k is at most 198:** odd numbers are caught by rule 1 first, so only *even* numbers
starting with 1 reach rule 2: 10, 12, …, 18 and 100, 102, …, 198.

### Level 2: pipe

N is the payload size in bytes.

| Operation | Time | Space | Notes |
|---|---|---|---|
| `ProcessMessage::serialize` | O(N) | O(N) | Header and payload in one exactly-sized buffer |
| `PipeClient::send` | O(N) | O(1) extra | **One `WriteFile` call** per message |
| `PipeServer::receive` | O(N) | O(N) | 5-byte header on the stack; payload read **straight into the string the message owns** (one allocation, no copy) |
| Printing in PipeServer | O(N) | O(1) extra | One write to stdout |

### Smaller optimizations

- **One list, not two.** The "starts with 1" handler writes the list in its original
  order, then **sorts the same vector in place** and writes it again. It never keeps a
  second copy.
- **`std::sort` instead of counting sort.** A counting sort would cost O(k + 999). With
  k ≤ 198, that is slower than O(k log k) and uses more memory, so `std::sort` wins at
  this size.
- **Strings are allocated once.** Each output string reserves its final size up front,
  and `std::format_to` appends into it directly, so there are no temporary strings.
- **Output is not flushed per line.** Lines end with `'\n'` rather than `std::endl`,
  and iostreams are unsynced from C stdio.
- **64 KB pipe buffer.** Typical messages fit in the kernel buffer, so NumberManager's
  write returns without waiting for the server to read.

---

## Testing

`UnitTests` uses a small built-in framework (`TestFramework.h`) instead of a third-party
library, so the solution builds without downloading anything. Highlights:

- **The whole range is checked.** Every number from 1 to 999 is classified and compared
  with a separate reference written with strings, which checks the rule order completely.
- **Edge cases of the rule order** are tested directly: `15` is odd, not "starts with 1",
  and `100` is "starts with 1", not "three digits".
- **The "starts with 1" output is parsed back.** The test checks that the list has N
  values, all in range, and that the ordered list is a sorted copy of the original list.
- **The spec example (`12 311 222 32`) runs end to end** through the processor.
- **Random numbers:** the generator is checked to stay within range and to repeat
  exactly with the same seed.
- **Bad arguments are rejected.**
- **`ProcessMessage`:**
  - the exact bytes on the wire are checked
  - messages survive serialize → deserialize, including an empty payload
  - an unknown type, an oversized payload, and truncated or padded buffers are rejected
- **Pipes, with real Win32 calls in one process:**
  - messages arrive in order
  - data sent just before the client disconnects is still delivered
  - a client fails cleanly when no server is running
  - a second server can't claim the same name
  - `PipeSink` sends exactly the text the console prints

---

## Level 3: IAT hook (design)

Level 3 is **designed but not implemented** in this submission, for lack of time.
This section records the intended design so it can be built on the groundwork already
in place.

### Goal

Intercept each `ProcessMessage` as NumberManager writes it to the pipe, print it, then
let it continue to the pipe server unchanged. The hook runs **inside the NumberManager
process** — no code is injected into another process, and the pipe server still receives
exactly the same bytes.

### How it would work

When NumberManager sends a message, the real system call is `WriteFile`, made from
`PipeClient::send`. Because `WriteFile` is an imported function, the call goes through a
slot in NumberManager's **Import Address Table (IAT)**. Overwriting that one slot with a
detour of the same signature redirects every `WriteFile` call the process makes into our
code first:

```
PipeClient::send ─► WriteFile import slot ─► detour ─► decode + print ProcessMessage
                                                  │
                                                  └─► real WriteFile ─► pipe ─► PipeServer
```

The detour would:

1. Pass the call straight through unless `GetFileType(handle) == FILE_TYPE_PIPE`, so
   console writes are never touched.
2. Decode the buffer with `ProcessMessage::deserialize` (wrapped in try/catch, so
   non-message data is ignored rather than printed as garbage).
3. Print the decoded message as `[HOOK] ...`.
4. Call the **original** `WriteFile` and return its result unchanged.

### Planned structure

- A **separate static-library project, `NumberHook`**, linked into NumberManager, so the
  hook lives *inside* the executable.
- `IFunctionPatch` — a small interface (`install` / `uninstall` / `original`). This is
  the seam that lets the hooking mechanism be swapped later (for example to the
  [MinHook](https://github.com/TsudaKageyu/minhook) library) without changing the hook
  logic.
- `IatPatch` — the IAT implementation of `IFunctionPatch`: it walks the module's PE
  import table to find the `WriteFile` slot, makes the page writable with
  `VirtualProtect`, saves the original pointer and writes the detour, and restores the
  original on `uninstall()` / destruction (RAII).
- `WriteFilePipeHook` — ties `WriteFile` to `ProcessMessage`: it owns the patch, provides
  the detour, and reports each decoded message through a callback (print in the app,
  record in a test).

### Why the existing code is ready for it

- `PipeClient::send` already issues a **single `WriteFile`** carrying one complete
  serialized message, so the detour sees a whole `ProcessMessage` in one buffer.
- `ProcessMessage::deserialize` already parses and validates a full message from a byte
  span.
- The call is made from NumberManager's own code, so the import to patch is in
  NumberManager's IAT.

### Planned integration and safety

- Enabled with a `--hook` flag on NumberManager, so default (Level 2) behaviour is
  unchanged.
- A `thread_local` re-entrancy guard, so the hook can never process a `WriteFile` issued
  by its own printing.
- Restricted to pipe handles via `GetFileType`.
- RAII restore of the IAT slot, so the patch is always reverted.

---

## Commit history

Commits follow the [seven rules of a great Git commit message](https://cbea.ms/git-commit/):
a short subject in imperative mood, and a body that explains *what* changed and *why*.

### A note on the AI model used

This project was built with Claude Code. Part way through, the model was switched from
**Claude Opus 5.5 to Claude Opus 4.8**. Commits up to and including Level 2's
documentation were co-authored by Opus 5.5; any later commits are co-authored by Opus 4.8,
as recorded in the `Co-Authored-By` trailers.
