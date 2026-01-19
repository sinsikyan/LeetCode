#include "nodes.hpp"

ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
	int carry =0;
	ListNode *ans = new ListNode(), *ptr;
	ptr = ans;

	while(l1||l2){
		int n1 =0, n2=0;

		if(l1){
			n1=l1->val;
			l1=l1->next;
		}
		if(l2){
			n2=l2->val;
			l2=l2->next;
		}

		int sum = n1+n2+carry;
		carry = sum /10;
		sum%=10;

		ptr->next=new ListNode (sum);
		ptr = ptr->next;
	}
	if(carry)
		ptr->next = new ListNode(1);

	return ans->next;
}

#include "assert.hpp"

int main() {
    {
        ListNode* l1 = new ListNode(2, new ListNode(4, new ListNode(3)));
        ListNode* l2 = new ListNode(5, new ListNode(6, new ListNode(4)));
        ListNode* result = addTwoNumbers(l1, l2);
        ASSERT_EQ(result->val, 7);
        ASSERT_EQ(result->next->val, 0);
        ASSERT_EQ(result->next->next->val, 8);
    }
    {
        ListNode* l1 = new ListNode(0);
        ListNode* l2 = new ListNode(0);
        ListNode* result = addTwoNumbers(l1, l2);
        ASSERT_EQ(result->val, 0);
    }
    {
        ListNode* l1 = new ListNode(9, new ListNode(9, new ListNode(9, new ListNode(9, new ListNode(9, new ListNode(9, new ListNode(9)))))));
        ListNode* l2 = new ListNode(9, new ListNode(9, new ListNode(9, new ListNode(9))));
        ListNode* result = addTwoNumbers(l1, l2);
        ASSERT_EQ(result->val, 8);
        ASSERT_EQ(result->next->val, 9);
        ASSERT_EQ(result->next->next->val, 9);
        ASSERT_EQ(result->next->next->next->val, 9);
        ASSERT_EQ(result->next->next->next->next->val, 0);
        ASSERT_EQ(result->next->next->next->next->next->val, 0);
        ASSERT_EQ(result->next->next->next->next->next->next->val, 0);
        ASSERT_EQ(result->next->next->next->next->next->next->next->val, 1);
    }
    return 0;
}