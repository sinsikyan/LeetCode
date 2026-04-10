#pragma once
#include <iostream>

#define ASSERT_TRUE(cond) assert_true((cond), #cond, __LINE__)
#define ASSERT_FALSE(cond) assert_false((cond), #cond, __LINE__)
#define ASSERT_EQ(lhs, rhs) assert_eq((lhs), (rhs), #lhs, #rhs, __LINE__)
#define ASSERT_CLONE(lhs, rhs) assert_clone((lhs), (rhs), #lhs, #rhs, __LINE__)

struct TestReport {
    static void count_pass() {
        pass_count++;
    }

    static void count_fail() {
        fail_count++;
    }

    ~TestReport() {
        std::cout << "\n---test report---" << std::endl;
        if (pass_count + fail_count == 0) {
            std::cout << "no test found" << std::endl;
            exit(EXIT_FAILURE);
        }
        if (fail_count==0) {
            std::cout << "all " << pass_count << " tests passed ✅" << std::endl;
        } else {
            std::cerr << fail_count << " test(s) failed ❌\n";
            exit(EXIT_FAILURE);
        }
    }

private:
    inline static int pass_count = 0;
    inline static int fail_count = 0;
};

static TestReport singleton;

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

namespace {
    inline void assert_true(bool cond, const char* expr, int line) {
        if (cond) {
            TestReport::count_pass();
            std::cout << "Line " << line << " passed: " << expr << " is true\n";
        } else {
            TestReport::count_fail();
            std::cerr << "Line " << line << " failed: " << expr << std::endl;
            std::cerr << "\tExpected: true\n";
            std::cerr << "\tActually: false\n";
        }
    }

    inline void assert_false(bool cond, const char* expr, int line) {
        if (!cond) {
            TestReport::count_pass();
            std::cout << "Line " << line << " passed: " << expr << " is false\n";
        } else {
            TestReport::count_fail();
            std::cerr << "Line " << line << " failed: " << expr << std::endl;
            std::cerr << "\tExpected: false\n";
            std::cerr << "\tActually: true\n";
        }
    }

    template <typename L, typename R>
    inline void assert_eq(
        const L& lhs, const R& rhs,
        const char* lhs_str, const char* rhs_str, int line
    ) {
        if (lhs == rhs) {
            TestReport::count_pass();
            std::cout << "Line " << line << " passed: " << lhs_str << " == " << rhs_str << "\n";
        } else {
            TestReport::count_fail();
            std::cerr << "Line " << line << " failed: " << lhs_str << " != " << rhs_str << "\n";
            std::cerr << "\tExpected: " << rhs << std::endl;
            std::cerr << "\tActually: " << lhs << std::endl;
        }
    }

    template <typename L, typename R>
    inline void assert_clone(
        const L& lhs, const R& rhs,
        const char* lhs_str, const char* rhs_str, int line
    ) {

        // Ensure both are pointers
        if constexpr (!std::is_pointer_v<L> || !std::is_pointer_v<R>) {
            TestReport::count_fail();
            std::cerr << "Line " << line << " type error: " << lhs_str << " or " << rhs_str << " is not a pointer\n";
            return;
        }

        // Handle null pointers
        if (lhs == nullptr || rhs == nullptr) {
            TestReport::count_pass();
            std::cout << "Line " << line << " passed: " << lhs_str << " == " << rhs_str << " (both null pointers)\n";
            return;
        }

        // Compare pointed-to values
        if (*lhs == *rhs) {
            TestReport::count_pass();
            std::cout << "Line " << line << " passed: " << lhs_str << " == " << rhs_str << "\n";
        } else {
            TestReport::count_fail();
            std::cerr << "Line " << line << " failed: " << lhs_str << " != " << rhs_str << "\n";
            std::cerr << "\tExpected: " << rhs << std::endl;
            std::cerr << "\tActually: " << lhs << std::endl;
        }
    }
};

