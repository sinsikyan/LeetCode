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
    {
        ListNode* head = new ListNode(18, new ListNode(6, new ListNode(10, new ListNode(3))));
        ListNode* expected = new ListNode(18, new ListNode(6, new ListNode(6, new ListNode(2, new ListNode(10, new ListNode(1, new ListNode(3)))))));
        ASSERT_CLONE(insertGreatestCommonDivisors(head), expected);
    }
    {
        ListNode* head = new ListNode(4);
        ListNode* expected = new ListNode(4);
        ASSERT_CLONE(insertGreatestCommonDivisors(head), expected);
    }
    return 0;
}