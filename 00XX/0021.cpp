#include "nodes.hpp"

ListNode* mergeTwoLists(ListNode* list1, ListNode* list2) {
	ListNode *ans = new ListNode(), *ptr = ans;

	while (list1 || list2) {
		int n1 = 111, n2 = 111;
		if(list1) {
			n1=list1->val;
		}
		if(list2){
			n2=list2->val;
		}

		if(n1<n2){
			ptr->next = new ListNode ( n1 );
			list1=list1->next;
		}else{
			ptr->next = new ListNode ( n2 );
			list2=list2->next;
		}

		ptr = ptr->next;
	}

	return ans->next;
}

#include "assert.hpp"

int main() {
    {
        ListNode* list1 = new ListNode(1, new ListNode(2, new ListNode(4)));
        ListNode* list2 = new ListNode(1, new ListNode(3, new ListNode(4)));
        ListNode* result = mergeTwoLists(list1, list2);
        ASSERT_EQ(result->val, 1);
        ASSERT_EQ(result->next->val, 1);
        ASSERT_EQ(result->next->next->val, 2);
        ASSERT_EQ(result->next->next->next->val, 3);
        ASSERT_EQ(result->next->next->next->next->val, 4);
        ASSERT_EQ(result->next->next->next->next->next->val, 4);
    }
    {
        ListNode* list1 = nullptr;
        ListNode* list2 = nullptr;
        ListNode* result = mergeTwoLists(list1, list2);
        ASSERT_EQ(result, nullptr);
    }
    {
        ListNode* list1 = nullptr;
        ListNode* list2 = new ListNode(0);
        ListNode* result = mergeTwoLists(list1, list2);
        ASSERT_EQ(result->val, 0);
    }
    return 0;
}