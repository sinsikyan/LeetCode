#include "nodes.hpp"

ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode* fast =head;
    ListNode* slow =head;

    while(n-->0) fast=fast->next;
    if (fast==nullptr) return head->next; 
    // for cases that remove the first element
    while (fast->next) {
        slow = slow->next;
        fast = fast->next;
    }
    slow->next = slow->next->next;
    return head;
}

#include "assert.hpp"

int main() {
    ListNode *head, *expected;

    head = ListNode::fromVec({1, 2, 3, 4, 5});
    expected = ListNode::fromVec({1, 2, 3, 5});
    ASSERT_CLONE(removeNthFromEnd(head, 2), expected);

    head = ListNode::fromVec({1});
    expected = nullptr;
    ASSERT_CLONE(removeNthFromEnd(head, 1), expected);

    head = ListNode::fromVec({1, 2});
    expected = ListNode::fromVec({1});
    ASSERT_CLONE(removeNthFromEnd(head, 1), expected);
}