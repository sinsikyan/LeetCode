#include <cstddef>

#include "nodes.hpp"

bool hasCycle(ListNode *head) {
	ListNode *slow = head;
	ListNode *fast = head;
	while(fast && fast->next){
		slow = slow->next;
		fast = fast->next->next;
		if(slow == fast){
			return true;
		}
	}
	return false;
}

#include "assert.hpp"

int main() {
    ListNode* head;

    head = ListNode::fromVec({3,2,0,-4});
    head->next->next->next->next = head->next; // Create a cycle
    ASSERT_TRUE(hasCycle(head));

    head = ListNode::fromVec({1,2});
    head->next->next = head; // Create a cycle
    ASSERT_TRUE(hasCycle(head));

    head = new ListNode(1);
    ASSERT_FALSE(hasCycle(head));
}