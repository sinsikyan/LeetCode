#pragma once
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <type_traits>
#include <vector>
using namespace std;

#define ASSERT_TRUE(cond) _assert_true((cond), #cond, __FILE__ , __LINE__)
#define ASSERT_FALSE(cond) _assert_false((cond), #cond, __FILE__ , __LINE__)
#define ASSERT_EQ(lhs, rhs) _assert_eq((lhs), (rhs), #lhs, #rhs, __FILE__ , __LINE__)
#define ASSERT_EQ_SET(lhs, rhs) _assert_eq_set((lhs), (rhs), #lhs, #rhs, __FILE__ , __LINE__)
#define ASSERT_CLONE(lhs, rhs) _assert_clone((lhs), (rhs), #lhs, #rhs, __FILE__ , __LINE__)

// Generic overload for containers with begin()/end()
// Helper to detect std::basic_string specializations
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

inline void _assert_true(
    bool cond, const char* expr,
    const char* file, int line
) {
    string filename = std::filesystem::path(file).filename().string();
    if (cond) {
        TestReport::count_pass();
        std::cout << filename << " Line " << line << " passed: " << expr << " is true\n";
    } else {
        TestReport::count_fail();
        std::cerr << filename << " Line " << line << " failed: " << expr << std::endl;
        std::cerr << "\tExpected: true\n";
        std::cerr << "\tActually: false\n";
    }
}

inline void _assert_false(
    bool cond, const char* expr,
    const char* file, int line
) {
    string filename = std::filesystem::path(file).filename().string();
    if (!cond) {
        TestReport::count_pass();
        std::cout << filename << " Line " << line
                  << " passed: " << expr << " is false\n";
    } else {
        TestReport::count_fail();
        std::cerr << filename << " Line " << line
                  << " failed: " << expr << std::endl;
        std::cerr << "\tExpected: false\n";
        std::cerr << "\tActually: true\n";
    }
}

template <typename L, typename R>
inline void _assert_eq(
    const L& lhs, const R& rhs,
    const char* lhs_str, const char* rhs_str,
    const char* file, int line
) {
    string filename = std::filesystem::path(file).filename().string();
    if (lhs == rhs) {
        TestReport::count_pass();
        std::cout << filename << " Line " << line
                  << " passed: " << lhs_str << " == " << rhs_str << "\n";
    } else {
        TestReport::count_fail();
        std::cerr << filename << " Line " << line
                  << " failed: " << lhs_str << " != " << rhs_str << "\n";
        std::cerr << "\tExpected: " << rhs << std::endl;
        std::cerr << "\tActually: " << lhs << std::endl;
    }
}

template <typename T>
inline vector<vector<T>> _canonicalize_set(const vector<vector<T>>& input) {
    vector<vector<T>> result = input;
    for (auto& inner : result) {
        sort(inner.begin(), inner.end());
    }
    sort(result.begin(), result.end());
    return result;
}

template <typename T>
inline void _assert_eq_set(
    const vector<vector<T>>& lhs, const vector<vector<T>>& rhs,
    const char* lhs_str, const char* rhs_str,
    const char* file, int line
) {
    string filename = std::filesystem::path(file).filename().string();
    auto lhs_canonical = _canonicalize_set(lhs);
    auto rhs_canonical = _canonicalize_set(rhs);

    if (lhs_canonical == rhs_canonical) {
        TestReport::count_pass();
        std::cout << filename << " Line " << line
                  << " passed: " << lhs_str << " == " << rhs_str << " (as set)\n";
    } else {
        TestReport::count_fail();
        std::cerr << filename << " Line " << line
                  << " failed: " << lhs_str << " != " << rhs_str << " (as set)\n";
        std::cerr << "\tExpected: " << rhs << std::endl;
        std::cerr << "\tActually: " << lhs << std::endl;
    }
}

template <typename L, typename R>
inline void _assert_clone(
    const L& lhs, const R& rhs,
    const char* lhs_str, const char* rhs_str,
    const char* file, int line
) {
    std::string filename = std::filesystem::path(file).filename().string();

    constexpr bool lhs_is_ptr     = std::is_pointer_v<L>;
    constexpr bool lhs_is_nullptr = std::is_same_v<L, std::nullptr_t>;
    constexpr bool rhs_is_ptr     = std::is_pointer_v<R>;
    constexpr bool rhs_is_nullptr = std::is_same_v<R, std::nullptr_t>;

    // Type check
    if constexpr ((!lhs_is_ptr && !lhs_is_nullptr) || (!rhs_is_ptr && !rhs_is_nullptr)) {
        TestReport::count_fail();
        std::cerr << filename << " Line " << line
                  << " type error: " << lhs_str << " or " << rhs_str
                  << " is not a pointer or nullptr\n";
        return;
    }

    // Both nullptr_t
    if constexpr (lhs_is_nullptr && rhs_is_nullptr) {
        TestReport::count_pass();
        std::cout << filename << " Line " << line
                  << " passed: " << lhs_str << " == " << rhs_str
                  << " (both null pointers)\n";
        return;
    }

    // lhs is nullptr_t
    if constexpr (lhs_is_nullptr) {
        if (rhs == nullptr) {
            TestReport::count_pass();
            std::cout << filename << " Line " << line
                      << " passed: " << lhs_str << " == " << rhs_str
                      << " (both null pointers)\n";
        } else {
            TestReport::count_fail();
            std::cerr << filename << " Line " << line
                      << " failed: " << lhs_str << " and " << rhs_str
                      << " (one is null, the other is not)\n";
        }
        return;
    }

    // rhs is nullptr_t
    if constexpr (rhs_is_nullptr) {
        if (lhs == nullptr) {
            TestReport::count_pass();
            std::cout << filename << " Line " << line
                      << " passed: " << lhs_str << " == " << rhs_str
                      << " (both null pointers)\n";
        } else {
            TestReport::count_fail();
            std::cerr << filename << " Line " << line
                      << " failed: " << lhs_str << " and " << rhs_str
                      << " (one is null, the other is not)\n";
        }
        return;
    }

    // Both are regular pointers
    if (lhs == nullptr || rhs == nullptr) {
        if (lhs == nullptr && rhs == nullptr) {
            TestReport::count_pass();
            std::cout << filename << " Line " << line
                      << " passed: " << lhs_str << " == " << rhs_str
                      << " (both null pointers)\n";
        } else {
            TestReport::count_fail();
            std::cerr << filename << " Line " << line
                      << " failed: " << lhs_str << " and " << rhs_str
                      << " (one is null, the other is not)\n";
        }
        return;
    }

    // Compare pointed-to values
    if (*lhs == *rhs) {
        TestReport::count_pass();
        std::cout << filename << " Line " << line
                  << " passed: " << lhs_str << " == " << rhs_str << "\n";
        return;
    }

    TestReport::count_fail();
    std::cerr << filename << " Line " << line
              << " failed: " << lhs_str << " != " << rhs_str << "\n";
    std::cerr << "\tExpected: " << *rhs << std::endl;
    std::cerr << "\tActually: " << *lhs << std::endl;
}
