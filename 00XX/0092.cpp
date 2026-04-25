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
    ListNode *head, *expected;
    
    head = ListNode::fromVec({1, 2, 3, 4, 5});
    expected = ListNode::fromVec({1, 4, 3, 2, 5});
    ASSERT_CLONE(reverseBetween(head, 2, 4), expected);

    head = ListNode::fromVec({5});
    expected = ListNode::fromVec({5});
    ASSERT_CLONE(reverseBetween(head, 1, 1), expected);
}