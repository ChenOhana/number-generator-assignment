#pragma once

// Minimal dependency-free test framework: TEST_CASE registers a function,
// CHECK* macros throw on failure, runAllTests() reports the results.

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace test {

struct TestCase {
    std::string_view name;
    void (*body)();
};

struct Failure {
    std::string message;
};

inline std::vector<TestCase>& registry()
{
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(std::string_view name, void (*body)()) { registry().push_back({name, body}); }
};

inline int runAllTests()
{
    int failed = 0;
    for (const TestCase& test : registry()) {
        try {
            test.body();
            std::cout << "[  PASSED  ] " << test.name << '\n';
        } catch (const Failure& failure) {
            ++failed;
            std::cout << "[  FAILED  ] " << test.name << "\n    " << failure.message << '\n';
        } catch (const std::exception& error) {
            ++failed;
            std::cout << "[  FAILED  ] " << test.name << "\n    unexpected exception: "
                      << error.what() << '\n';
        }
    }
    std::cout << '\n' << registry().size() - failed << '/' << registry().size()
              << " tests passed\n";
    return failed == 0 ? 0 : 1;
}

template <typename A, typename B>
[[noreturn]] void failEqual(const char* file, int line, const char* expression, const A& actual,
                            const B& expected)
{
    std::ostringstream message;
    message << file << '(' << line << "): CHECK_EQ(" << expression << ")\n      actual:   "
            << actual << "\n      expected: " << expected;
    throw Failure{message.str()};
}

} // namespace test

#define TEST_CASE(name)                                                     \
    static void name();                                                     \
    static const test::Registrar name##_registrar{#name, &name};            \
    static void name()

#define CHECK(expr)                                                         \
    do {                                                                    \
        if (!(expr)) {                                                      \
            std::ostringstream message_;                                    \
            message_ << __FILE__ << '(' << __LINE__ << "): CHECK(" #expr ")"; \
            throw test::Failure{message_.str()};                            \
        }                                                                   \
    } while (false)

#define CHECK_EQ(actual, expected)                                          \
    do {                                                                    \
        const auto& actual_ = (actual);                                     \
        const auto& expected_ = (expected);                                 \
        if (!(actual_ == expected_)) {                                      \
            test::failEqual(__FILE__, __LINE__, #actual ", " #expected,     \
                            actual_, expected_);                            \
        }                                                                   \
    } while (false)

#define CHECK_THROWS(expr, ExceptionType)                                   \
    do {                                                                    \
        bool thrown_ = false;                                               \
        try {                                                               \
            (void)(expr);                                                   \
        } catch (const ExceptionType&) {                                    \
            thrown_ = true;                                                 \
        }                                                                   \
        CHECK(thrown_ && "expected " #ExceptionType);                       \
    } while (false)
