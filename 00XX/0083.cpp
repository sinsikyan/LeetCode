#include "nodes.hpp"

ListNode* deleteDuplicates(ListNode* head) {
    if (!head) return head;
    ListNode *ptr = head;

    while (ptr->next != nullptr) {
        if (ptr->val == ptr->next->val) {
            ptr->next = ptr->next->next;
        } else {
            ptr = ptr->next;
        }
    }
    return head;
}

#include "assert.hpp"

int main() {
    ListNode *head, *expected;

    head = nullptr;
    expected = nullptr;
    ASSERT_CLONE(deleteDuplicates(head), expected);
    
    head = ListNode::fromVec({1,1,2});
    expected = ListNode::fromVec({1,2});
    ASSERT_CLONE(deleteDuplicates(head), expected);

    head = ListNode::fromVec({1,1,2,3,3});
    expected = ListNode::fromVec({1,2,3});
    ASSERT_CLONE(deleteDuplicates(head), expected);
}