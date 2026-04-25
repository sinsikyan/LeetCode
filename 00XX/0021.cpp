#include "nodes.hpp"

ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
    ListNode dummy(0);
    ListNode* tail = &dummy;

    while (list1 && list2) {
        if (list1->val < list2->val) {
            tail->next = list1;
            list1 = list1->next;
        } else {
            tail->next = list2;
            list2 = list2->next;
        }
        tail = tail->next;
    }
    // Append remaining nodes
    tail->next = list1 ? list1 : list2;

    return dummy.next;
}

#include "assert.hpp"

int main() {
    ListNode *list1, *list2, *expected;

    list1 = ListNode::fromVec({1, 2, 4});
    list2 = ListNode::fromVec({1, 3, 4});
    expected = ListNode::fromVec({1, 1, 2, 3, 4, 4});
    ASSERT_CLONE(mergeTwoLists(list1, list2), expected);

    list1 = nullptr;
    list2 = nullptr;
    expected = nullptr;
    ASSERT_CLONE(mergeTwoLists(list1, list2), expected);

    list1 = nullptr;
    list2 = ListNode::fromVec({0});
    expected = ListNode::fromVec({0});
    ASSERT_CLONE(mergeTwoLists(list1, list2), expected);
}