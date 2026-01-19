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
    {
        ListNode* head = new ListNode(3);
        head->next = new ListNode(2);
        head->next->next = new ListNode(0);
        head->next->next->next = new ListNode(-4);
        head->next->next->next->next = head->next; // Create a cycle
        ASSERT_TRUE(hasCycle(head));
    }
    {
        ListNode* head = new ListNode(1);
        head->next = new ListNode(2);
        head->next->next = head; // Create a cycle
        ASSERT_TRUE(hasCycle(head));
    }
    {
        ListNode* head = new ListNode(1);
        ASSERT_FALSE(hasCycle(head));
    }
    return 0;
}