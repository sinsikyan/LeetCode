#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <unordered_set>
using namespace std;

#include "assert.hpp"
#include "nodes.hpp"

int main() {
    // Basic assertion macros
    ASSERT_EQ(1 + 1, 2);
    ASSERT_TRUE(3 > 2);
    ASSERT_FALSE(2 > 3);

    // Containers: equality and streaming
    vector<int> v{1, 2, 3};
    vector<int> expected{1, 2, 3};
    ASSERT_EQ(v, expected);

    // Ensure std::string still prints normally (excluded from generic printer)
    string s = "hello";
    // Test: ASSERT_EQ for std::string
    ASSERT_EQ(s, string("hello"));

    // Test: ASSERT_EQ for unordered_set (order-independent equality)
    unordered_set<int> us{1, 2, 3};
    unordered_set<int> expected_us{3, 2, 1};
    ASSERT_EQ(us, expected_us);

    // Uncomment to exercise a failing test:
    ASSERT_EQ(5, 6);

    ListNode* list1 = new ListNode(1, new ListNode(2, new ListNode(3)));
    ListNode* list2 = new ListNode(1, new ListNode(2, new ListNode(3)));
    ASSERT_MATCH(list1, list2);  // This will fail
}
