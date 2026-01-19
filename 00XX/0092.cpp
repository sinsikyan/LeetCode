#include "nodes.hpp"

ListNode* reverseBetween(ListNode* head, int left, int right) {
	if (!head || left == right) {
		return head;
	}

	ListNode* dummy = new ListNode(0);
	dummy->next = head;
	ListNode* prev = dummy;

	for (int i = 0; i < left - 1; i++) {
		prev = prev->next;
	}

	ListNode* cur = prev->next;

	for (int i = 0; i < right - left; i++) {
		ListNode* temp = cur->next;
		cur->next = temp->next;
		temp->next = prev->next;
		prev->next = temp;
	}

	return dummy->next;        
}

#include "assert.hpp"

int main() {
    {
        ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4, new ListNode(5)))));
        int left = 2, right = 4;
        ListNode* result = reverseBetween(head, left, right);
        ASSERT_EQ(result->val, 1);
        ASSERT_EQ(result->next->val, 4);
        ASSERT_EQ(result->next->next->val, 3);
        ASSERT_EQ(result->next->next->next->val, 2);
        ASSERT_EQ(result->next->next->next->next->val, 5);
    }
    {
        ListNode* head = new ListNode(5);
        int left = 1, right = 1;
        ListNode* result = reverseBetween(head, left, right);
        ASSERT_EQ(result->val, 5);
        ASSERT_EQ(result->next, nullptr);
    }
    return 0;
}