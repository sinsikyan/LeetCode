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
    ListNode *l1, *l2, *expected;

    l1 = ListNode::fromVec({2, 4, 3});
    l2 = ListNode::fromVec({5, 6, 4});
    expected = ListNode::fromVec({7, 0, 8});
    ASSERT_CLONE(addTwoNumbers(l1, l2), expected);

	l1 = ListNode::fromVec({2, 4, 3});
    l2 = ListNode::fromVec({5, 6, 4});
    expected = ListNode::fromVec({7, 0, 8});
    ASSERT_CLONE(addTwoNumbers(l1, l2), expected);

    l1 = ListNode::fromVec({0});
    l2 = ListNode::fromVec({0});
    expected = ListNode::fromVec({0});
    ASSERT_CLONE(addTwoNumbers(l1, l2), expected);

    l1 = ListNode::fromVec({9, 9, 9, 9, 9, 9, 9});
    l2 = ListNode::fromVec({9, 9, 9, 9});
    expected = ListNode::fromVec({8, 9, 9, 9, 0, 0, 0, 1});
    ASSERT_CLONE(addTwoNumbers(l1, l2), expected);
}

/*




*/