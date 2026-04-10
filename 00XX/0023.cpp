#include "nodes.hpp"

ListNode* merge2Lists(ListNode *list1, ListNode *list2) {
    ListNode *dummy =new ListNode(0);
    ListNode *ptr =dummy;
    while (list1 and list2) {
        if (list1->val < list2->val) {
            ptr->next =list1;
            list1 =list1->next;
        } else {
            ptr->next =list2;
            list2 =list2->next;
        }
        ptr =ptr->next;
    }

    if (list1) ptr->next =list1;
    if (list2) ptr->next =list2;
    return dummy->next;
}

ListNode* mergeKLists(vector<ListNode*>& lists) {
    if (lists.size()==0) return nullptr;
    if (lists.size()==1) return lists[0];
    vector<ListNode*> nextLists;

    for (int i=0; i<lists.size(); i+=2) {
        if (i+1<lists.size())
            nextLists.push_back(merge2Lists(lists[i], lists[i+1]));
        else
            nextLists.push_back(lists[i]); 
    }

    if (nextLists.size() > 1) 
        return mergeKLists(nextLists);
    else
        return nextLists[0];
}

#include "assert.hpp"

int main() {
    {
        vector<ListNode*> lists;
        lists.push_back(nullptr);
        lists.push_back(nullptr);
        ListNode* expected = nullptr;
        ASSERT_CLONE(mergeKLists(lists), expected);
    }
    {
        vector<ListNode*> lists;
        lists.push_back(nullptr);
        lists.push_back(new ListNode(0));
        ASSERT_CLONE(mergeKLists(lists), new ListNode(0));
    }
    {
        vector<ListNode*> lists;
        lists.push_back(new ListNode(1, new ListNode(4, new ListNode(5))));
        lists.push_back(new ListNode(1, new ListNode(3, new ListNode(4))));
        lists.push_back(new ListNode(2, new ListNode(6)));
        ListNode* expected = new ListNode(1, new ListNode(1, new ListNode(2, new ListNode(3, new ListNode(4, new ListNode(4, new ListNode(5, new ListNode(6))))))));
        ASSERT_CLONE(mergeKLists(lists), expected);
    }
    return 0;
}