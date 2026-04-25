#include "nodes.hpp"
#include "assert.hpp"

ListNode* mergeKLists(vector<ListNode*>& lists);

int main() {
    vector<ListNode*> lists;
    ListNode *expected;

    lists = {nullptr, nullptr};
    expected = nullptr;
    ASSERT_CLONE(mergeKLists(lists), expected);

    lists = {nullptr, new ListNode(0)};
    expected = new ListNode(0);
    ASSERT_CLONE(mergeKLists(lists), expected);

    lists = {
        ListNode::fromVec({1, 4, 5}),
        ListNode::fromVec({1, 3, 4}),
        ListNode::fromVec({2, 6})
    };
    expected = ListNode::fromVec({1, 1, 2, 3, 4, 4, 5, 6});
    ASSERT_CLONE(mergeKLists(lists), expected);
}