#pragma once
#include <iostream>

/*

#define ASSERT_EQ(lhs, rhs) assert_eq((lhs), (rhs), #lhs, #rhs)
template <typename L, typename R>
inline void assert_eq(
    const L& lhs,
    const R& rhs,
    const char* lhs_str,
    const char* rhs_str
) {    
    ++g_tests_run;
    if (lhs == rhs) {
        std::cout << "Test passed: " << lhs_str << " == " << rhs_str << "\n";
    } else {
        ++g_tests_failed;
        std::cerr << "Test failed: " << lhs_str << " == " << rhs_str << "\n"
            << " LHS: " << lhs << "\n"
            << " RHS: " << rhs << "\n";
    }
}

*/
// Macros for assertions



#define ASSERT_EQ(lhs, rhs) do { \
    ++g_tests_run; \
    auto _lhs = (lhs); \
    auto _rhs = (rhs); \
    if (_lhs == _rhs) { \
        std::cout << "Test passed: " << #lhs << " == " << #rhs << "\n"; \
    } else { \
        ++g_tests_failed; \
        std::cerr << "Test failed: " << #lhs << " == " << #rhs << "\n" \
                  << "  LHS: " << _lhs << "\n" \
                  << "  RHS: " << _rhs << "\n"; \
    } \
} while(0)

#define ASSERT_MATCH(lhs, rhs) do { \
    ++g_tests_run; \
    auto _lhs = (lhs); \
    auto _rhs = (rhs); \
    if constexpr (!std::is_pointer_v<decltype(_lhs)> || !std::is_pointer_v<decltype(_rhs)>) { \
        ++g_tests_failed; \
        std::cerr << "Type error: " << #lhs << " or " << #rhs << " is not a pointer\n"; \
        break; \
    } \
    if (_lhs == nullptr || _rhs == nullptr) { \
        std::cout << "Test passed: " << #lhs << " == " << #rhs << " (both null)\n"; \
        break; \
    } \
    if (*_lhs == *_rhs) { \
        std::cout << "Test passed: " << #lhs << " == " << #rhs << "\n"; \
    } else { \
        ++g_tests_failed; \
        std::cerr << "Test failed: " << #lhs << " == " << #rhs << "\n"; \
    } \
} while(0)

#define ASSERT_TRUE(cond) do { \
    ++g_tests_run; \
    if (cond) { \
        std::cout << "Test passed: " << #cond << "\n"; \
    } else { \
        ++g_tests_failed; \
        std::cerr << "Test failed: " << #cond << " should be true\n"; \
    } \
} while(0)

#define ASSERT_FALSE(cond) do { \
    ++g_tests_run; \
    if (!(cond)) { \
        std::cout << "Test passed: " << #cond << "\n"; \
    } else { \
        ++g_tests_failed; \
        std::cerr << "Test failed: " << #cond << " should be false\n"; \
    } \
} while(0)








// Generic overload for containers with begin()/end()
// Helper to detect std::basic_string specializations
#include <type_traits>

template <typename>
struct is_basic_string : std::false_type {};

template <typename CharT, typename Traits, typename Alloc>
struct is_basic_string<std::basic_string<CharT, Traits, Alloc>> : std::true_type {};

template <typename T,
          typename = std::enable_if_t<!is_basic_string<std::decay_t<T>>::value>,
          typename = decltype(std::begin(std::declval<T>())),
          typename = decltype(std::end(std::declval<T>()))>
std::ostream& operator<<(std::ostream& os, const T& container) {
    os << "{ ";
    for (auto it = std::begin(container); it != std::end(container); ++it) {
        if (it != std::begin(container)) os << ", ";
        os << *it;
    }
    os << " }";
    return os;
}





// Global counters
static int g_tests_run = 0;
static int g_tests_failed = 0;

// Core reporting function
inline void report_tests() {
    std::cout << "\n=== Test Summary ===\n";
    std::cout << "Total: " << g_tests_run
              << ", Failed: " << g_tests_failed
              << ", Passed: " << (g_tests_run - g_tests_failed) << "\n";
    if (g_tests_run == 0) {
        std::cerr << "no test found ❓\n";
        std::exit(EXIT_FAILURE);
    }
    if (g_tests_failed == 0) {
        std::cout << "All tests passed ✅\n";
    } else {
        std::cerr << g_tests_failed << " test(s) failed ❌\n";
        std::exit(EXIT_FAILURE);
    }
}

// Register report_tests to run automatically at program end
struct ReportRegistrar {
    ReportRegistrar() {
        if (std::atexit(report_tests) != 0) {
            std::cerr << "Failed to register report_tests\n";
        }
    }
};

// Instantiate once (global object ensures registration)
static ReportRegistrar g_report_registrar;