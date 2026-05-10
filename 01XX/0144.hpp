#include "nodes.hpp"
#include "assert.hpp"

vector<int> preorderTraversal(TreeNode* root);

int main() {
    TreeNode *root;
    vector<int> preorder;
    
    root= TreeNode::fromStr("1,2,3,4,5,null,8,null,null,6,7,9");
    preorder = {1,2,4,5,6,7,3,8,9};
    ASSERT_EQ(preorderTraversal(root), preorder);

    root= nullptr;
    preorder = {};
    ASSERT_EQ(preorderTraversal(root), preorder);

    root= TreeNode::fromStr("1");
    preorder = {1};
    ASSERT_EQ(preorderTraversal(root), preorder);
}