#include <stack>
using namespace std;
#include "nodes.hpp"

ListNode* reverseKGroup(ListNode* head, int k) {
	stack<ListNode*> sk;
	ListNode* ptr =head;
	for(int i=1; i<=k; i++){
		if (ptr==nullptr) return head;
		sk.push(ptr);
		ptr=ptr->next;
	}
	ListNode* tail =ptr;
	head =sk.top(); sk.pop();
	ptr =head;
	while(!sk.empty()){
		ptr->next =sk.top();
		sk.pop();
		ptr =ptr->next;
	}
	ptr->next =reverseKGroup(tail, k);
	return head;
}

#include "assert.hpp"

int main() {
    {
        ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4, new ListNode(5)))));
        int k = 2;
        ListNode* result = reverseKGroup(head, k);
        ASSERT_EQ(result->val, 2);
        ASSERT_EQ(result->next->val, 1);
        ASSERT_EQ(result->next->next->val, 4);
        ASSERT_EQ(result->next->next->next->val, 3);
        ASSERT_EQ(result->next->next->next->next->val, 5);
    }
    {
        ListNode* head = new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4, new ListNode(5)))));
        int k = 3;
        ListNode* result = reverseKGroup(head, k);
        ASSERT_EQ(result->val, 3);
        ASSERT_EQ(result->next->val, 2);
        ASSERT_EQ(result->next->next->val, 1);
        ASSERT_EQ(result->next->next->next->val, 4);
        ASSERT_EQ(result->next->next->next->next->val, 5);
    }
    return 0;
}