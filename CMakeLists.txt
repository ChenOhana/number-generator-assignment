cmake_minimum_required(VERSION 3.25)
project(NumberManager VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    # Strict conformance and warnings-as-errors keep the code base honest.
    add_compile_options(/W4 /WX /permissive- /utf-8 /EHsc)
endif()

# ---------------------------------------------------------------------------
# Core domain logic: classification and category handling.
# ---------------------------------------------------------------------------
add_library(NumberCore STATIC
    src/core/CategoryHandlers.cpp
    src/core/NumberProcessor.cpp
    src/core/RandomNumberGenerator.cpp
)
target_include_directories(NumberCore PUBLIC src/core)

# ---------------------------------------------------------------------------
# Shared application helpers (command line, console output).
# ---------------------------------------------------------------------------
add_library(AppCommon STATIC src/apps/common/CommandLine.cpp)
target_include_directories(AppCommon PUBLIC src/apps/common)
target_link_libraries(AppCommon PUBLIC NumberCore)

# ---------------------------------------------------------------------------
# Level 1: console application.
# ---------------------------------------------------------------------------
add_executable(NumberManager src/apps/level1/main.cpp)
target_link_libraries(NumberManager PRIVATE AppCommon)

# ---------------------------------------------------------------------------
# Unit tests (dependency-free, run with `ctest --preset release`).
# ---------------------------------------------------------------------------
enable_testing()
add_executable(UnitTests
    tests/TestMain.cpp
    tests/ClassifierTests.cpp
    tests/HandlerTests.cpp
    tests/CommandLineTests.cpp
)
target_link_libraries(UnitTests PRIVATE AppCommon)
add_test(NAME UnitTests COMMAND UnitTests)
