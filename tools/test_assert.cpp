#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <unordered_set>
using namespace std;

#include "assert.hpp"
#include "nodes.hpp"

void test_pass() {
    // Basic assertion macros
    ASSERT_TRUE(3 > 2);
    ASSERT_FALSE(2 > 3);
    ASSERT_EQ(1 + 1, 2);

    // Containers: equality and streaming
    vector<int> v{1, 2, 3};
    vector<int> expected{1, 2, 3};
    ASSERT_EQ(v, expected);

    // Test: ASSERT_EQ for std::string
    // Ensure std::string still prints normally (excluded from generic printer)
    string s = "hello";
    ASSERT_EQ(s, string("hello"));

    // Test: ASSERT_EQ for unordered_set (order-independent equality)
    unordered_set<int> us{1, 2, 3};
    unordered_set<int> expected_us{3, 2, 1};
    ASSERT_EQ(us, expected_us);

    ListNode* list1 = new ListNode(1, new ListNode(2, new ListNode(3)));
    ListNode* list2 = new ListNode(1, new ListNode(2, new ListNode(3)));
    ASSERT_CLONE(list1, list2);
}

void test_fail() {
    // Basic assertion macros
    ASSERT_TRUE(3 == 2);
    ASSERT_FALSE(2 != 3);
    ASSERT_EQ(1 + 1, 3);

    // Containers: equality and streaming
    vector<int> v{1, 2, 3, 4};
    vector<int> expected{1, 2, 3};
    ASSERT_EQ(v, expected);

    // Test: ASSERT_EQ for std::string
    // Ensure std::string still prints normally (excluded from generic printer)
    string s = "hello 1";
    ASSERT_EQ(s, string("hello"));

    // Test: ASSERT_EQ for unordered_set (order-independent equality)
    unordered_set<int> us{1, 2, 3, 4};
    unordered_set<int> expected_us{3, 2, 1};
    ASSERT_EQ(us, expected_us);

    ListNode* list1 = new ListNode(1, new ListNode(2, new ListNode(4)));
    ListNode* list2 = new ListNode(1, new ListNode(2, new ListNode(3)));
    ASSERT_CLONE(list1, list2);  // This will fail  
}

int main() {
    test_fail();
}
