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
    ListNode *head, *expect;

    head = ListNode::fromVec({1, 2, 3, 4, 5});
    expect = ListNode::fromVec({1, 2, 3, 5});
    ASSERT_CLONE(removeNthFromEnd(head, 2), expect);

    head = ListNode::fromVec({1});
    ASSERT_CLONE(removeNthFromEnd(head, 1), nullptr);
    {
        ListNode* head = new ListNode(1);
        int n = 1;
        ListNode* result = removeNthFromEnd(head, n);
        ASSERT_EQ(result, nullptr);
    }
    {
        ListNode* head = new ListNode(1, new ListNode(2));
        int n = 1;
        ListNode* result = removeNthFromEnd(head, n);
        ASSERT_EQ(result->val, 1);
        ASSERT_EQ(result->next, nullptr);
    }
    return 0;
}