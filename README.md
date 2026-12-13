# Number Generator

A C++20 console application that selects random numbers, assigns each one to a
category, and runs that category's action. It is built step by step in three levels:

| Level | Goal | Status |
|---|---|---|
| 1 | Categorize random numbers and print the results to the console | ✅ Done |
| 2 | Split the work into two processes that talk over a **pipe** using a `ProcessMessage` class | 🚧 Planned |
| 3 | Add an **IAT hook** that intercepts each `ProcessMessage` written to the pipe, prints it, and forwards it unchanged | 🚧 Planned |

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
3. Set **NumberManager** as the startup project. You can pass arguments under
   *Project → Properties → Debugging → Command Arguments*, for example `4 --seed 42`.

### From the command line

```powershell
cd NumberGenerator
& "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" `
    NumberGenerator.sln /m /p:Configuration=Release /p:Platform=x64

.\bin\x64\Release\NumberManager.exe 4              # select 4 random numbers
.\bin\x64\Release\NumberManager.exe 4 --seed 42    # same output on every run
.\bin\x64\Release\NumberManager.exe                # asks how many numbers to select
.\bin\x64\Release\UnitTests.exe                    # run the tests by themselves
```

### Command line

```
NumberManager [count] [--seed <value>]
```

| Argument | Meaning |
|---|---|
| `count` | How many random numbers to select (1 – 1,000,000). If you leave it out, the program asks for it. |
| `--seed <value>` | Seed for the random generator. The same seed always gives the same output, which helps with demos and debugging. |

Bad input, such as `abc`, `0`, `4x` or a missing seed value, prints an error and a
usage line, and the program exits with code `1`.

---

## Project structure

```
.
├── README.md
└── NumberGenerator/
    ├── NumberGenerator.sln         Solution: one project per executable
    ├── Common.props                Compiler settings shared by all projects
    ├── Directory.Build.props       Defines $(SolutionRoot) for every project
    │
    ├── NumberManager/              ▶ Executable: the Level 1 console app
    │   ├── NumberManager.vcxproj
    │   └── main.cpp                Parse args, then: generate → process → publish to sink
    │
    ├── UnitTests/                  ▶ Executable: the test suite (runs after each build)
    │   ├── UnitTests.vcxproj
    │   ├── TestFramework.h         Small test framework with no outside dependencies
    │   ├── TestMain.cpp
    │   ├── ClassifierTests.cpp
    │   ├── HandlerTests.cpp
    │   └── CommandLineTests.cpp
    │
    └── src/                        Shared source code (no projects of its own)
        ├── core/                   Logic only, no I/O
        │   ├── Category.h              Category enum, in priority order
        │   ├── NumberClassifier.h      constexpr classify() and digit helpers
        │   ├── CategoryHandlers.h/.cpp One strategy class per category
        │   ├── NumberProcessor.h/.cpp  Classifies numbers and calls their handlers
        │   ├── NumberResult.h          Result of one number: number, category, text
        │   ├── IResultSink.h           Where results go (console now, pipe in Level 2)
        │   └── RandomNumberGenerator.h/.cpp  Seedable random numbers in 1..999
        └── common/                 Helpers shared by the executables
            ├── CommandLine.h/.cpp      Checks and parses the arguments
            └── ConsoleSink.h           IResultSink that writes to a stream
```

Each executable project compiles the shared files it needs from `src/`. In Solution
Explorer they appear under **core** and **common** folders.

---

## Design

```
main.cpp runs three separate steps:

  1. Generate   RandomNumberGenerator::generate(X)    ──► selected numbers
                                                             │
  2. Process    NumberProcessor::processAll(selected) ◄──────┘
                   │  classify(n) ──► Category
                   │  handlers_[category]->handle(n)     (O(1) array lookup)
                   ▼
                std::vector<NumberResult> { number, category, text }
                                                             │
  3. Publish    IResultSink::publish(selected, results) ◄────┘
                   ├──► ConsoleSink (Level 1)
                   └──► PipeSink    (Level 2, planned)
```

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
  - `main` then hands the numbers and the results to an `IResultSink`, so the
    logic doesn't know where its output ends up.
  - Level 2 will add a `PipeSink` that sends results over the pipe as
    `ProcessMessage` objects, without changing anything in `src/core`.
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

| Operation | Time | Space | Notes |
|---|---|---|---|
| `classify`, `leadingDigit`, `digitCount`, `digitProduct` | O(1) | O(1) | At most 3 loop iterations |
| Finding the handler | O(1) | O(1) | Array indexed by category |
| Odd / three digits / other handlers | O(1) | O(1) | One formatted string |
| "Starts with 1" handler | O(k log k) | O(k) | k = the number itself, **at most 198** (see below) |
| Selecting X numbers | O(X) | O(X) | `reserve` up front, so the vector is allocated once |
| Processing X numbers | O(X) | O(X) | Results kept in a vector reserved up front; each text has a fixed upper size |
| Publishing to a sink | O(X) | O(1) extra | One pass over the results |
| **Whole run** | **O(X)** | **O(X)** | The cost per number has a fixed upper limit |

**Why k is at most 198:** odd numbers are caught by rule 1 first, so only *even* numbers
starting with 1 reach rule 2: 10, 12, …, 18 and 100, 102, …, 198.

**Smaller optimizations:**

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

---

## Commit history

Commits follow the [seven rules of a great Git commit message](https://cbea.ms/git-commit/):
a short subject in imperative mood, and a body that explains *what* changed and *why*.
