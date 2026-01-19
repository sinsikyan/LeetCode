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
    {
        ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4, new ListNode(5)))));
        int n = 2;
        ListNode* result = removeNthFromEnd(head, n);
        ASSERT_EQ(result->val, 1);
        ASSERT_EQ(result->next->val, 2);
        ASSERT_EQ(result->next->next->val, 3);
        ASSERT_EQ(result->next->next->next->val, 5);
    }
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