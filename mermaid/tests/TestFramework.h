/**
 * The few things the tests need, so that no test library has to be added.
 */

#ifndef STRUCTURASYSTEMS_MERMAID_TESTFRAMEWORK_H
#define STRUCTURASYSTEMS_MERMAID_TESTFRAMEWORK_H

#include <chrono>
#include <cstdio>
#include <cstring>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace Testing {
    struct Case {
        const char *Name;
        std::function<void()> Run;
    };

    inline std::vector<Case> &cases() {
        static std::vector<Case> all;
        return all;
    }

    inline int &failures() {
        static int count = 0;
        return count;
    }

    struct Register {
        Register(const char *name, void (*run)()) { cases().push_back({name, run}); }
    };

    inline void fail(const char *file, int line, const std::string &what) {
        ++failures();
        std::cerr << file << ":" << line << ": failed: " << what << std::endl;
    }

    /**
     * Runs all cases, or only the one named.
     * @return the exit code; an unknown name is a failure.
     */
    inline int runAll(const char *only = nullptr) {
        std::size_t run = 0;
        for (const Case &test : cases()) {
            if (only != nullptr && std::strcmp(only, test.Name) != 0) continue;
            ++run;
            const int before = failures();
            const auto start = std::chrono::steady_clock::now();
            try {
                test.Run();
            } catch (const std::exception &exception) {
                fail(test.Name, 0, std::string("exception: ") + exception.what());
            }
            if (failures() != before) {
                std::cerr << "  in test " << test.Name << std::endl;
            }
            const std::chrono::duration<double> taken = std::chrono::steady_clock::now() - start;
            std::cout << test.Name << ": " << taken.count() << " s" << std::endl;
        }
        std::cout << run << " tests, " << failures() << " failed checks" << std::endl;
        return run > 0 && failures() == 0 ? 0 : 1;
    }
}

#define TEST(name)                                                     \
    static void name();                                                \
    static const Testing::Register register_##name(#name, &name);      \
    static void name()

#define CHECK(condition)                                               \
    do {                                                               \
        if (!(condition)) Testing::fail(__FILE__, __LINE__, #condition); \
    } while (false)

#define CHECK_EQ(actual, expected)                                     \
    do {                                                               \
        /* copies: the expressions may point into temporaries */       \
        const auto actualValue = (actual);                             \
        const auto expectedValue = (expected);                         \
        if (!(actualValue == expectedValue)) {                         \
            std::ostringstream message;                                \
            message << #actual << " is '" << actualValue << "', expected '" << expectedValue << "'"; \
            Testing::fail(__FILE__, __LINE__, message.str());          \
        }                                                              \
    } while (false)

#endif //STRUCTURASYSTEMS_MERMAID_TESTFRAMEWORK_H
