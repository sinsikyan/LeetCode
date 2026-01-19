#include "nodes.hpp"
#include "../assert.hpp"
#include <iostream>
using namespace std;

int main() {
    {
        cout << "\nTesting Original" << endl;
        ListNode* list1 = new ListNode(1, new ListNode(2, new ListNode(3)));
        ListNode* list2 = new ListNode(1, new ListNode(2, new ListNode(3)));
        ASSERT_MATCH(list1, list2);
        ListNode* list3 = new ListNode(1, new ListNode(2, new ListNode(4)));
        ASSERT_MATCH(list1, list3);
        
        TreeNode* tree1 = new TreeNode(1, new TreeNode(2), new TreeNode(3));
        TreeNode* tree2 = new TreeNode(1, new TreeNode(2), new TreeNode(3));
        ASSERT_MATCH(tree1, tree2);
        TreeNode* tree3 = new TreeNode(1, new TreeNode(2), new TreeNode(4));
        ASSERT_MATCH(tree1, tree3);
    }
    {
        cout << "\nTesting Nodes" << endl;
        Node* list1 = new Node(1, new Node(2, new Node(3)));
        Node* list2 = new Node(1, new Node(2, new Node(3)));
        ASSERT_MATCH(list1, list2);
        Node* list3 = new Node(1, new Node(2, new Node(4)));
        ASSERT_MATCH(list1, list3);

        Node* tree1 = new Node(1, new Node(2), new Node(3));
        Node* tree2 = new Node(1, new Node(2), new Node(3));
        ASSERT_MATCH(tree1, tree2);
        Node* tree3 = new Node(1, new Node(2), new Node(4));
        ASSERT_MATCH(tree1, tree3);
    }
}