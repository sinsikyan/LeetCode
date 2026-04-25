#include "nodes.hpp"

int EuclideanAlgo(int a, int b){
	while (b != 0) {
		int temp = b;
		b = a % b;
		a = temp;
	}
	return a; 
}

ListNode* insertGreatestCommonDivisors(ListNode* head) {
	if(head == nullptr) return nullptr;
	if(head->next == nullptr) return head;

	ListNode* next = head->next;
	head->next = new ListNode( EuclideanAlgo(head->val, next->val), next );

	insertGreatestCommonDivisors(next);
	return head;
}

#include "assert.hpp"

int main() {
	ListNode *head, *expected;

	head = ListNode::fromVec({18, 6, 10, 3});
	expected = ListNode::fromVec({18, 6, 6, 2, 10, 1, 3});
	ASSERT_CLONE(insertGreatestCommonDivisors(head), expected);

	head = ListNode::fromVec({4});
	expected = ListNode::fromVec({4});
	ASSERT_CLONE(insertGreatestCommonDivisors(head), expected);
}