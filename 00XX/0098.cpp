#include "nodes.hpp"

bool isValidBST(TreeNode* root, TreeNode*& prevNode) {
    if (!root) return true;
    if (!isValidBST(root->left, prevNode)) return false;
    if (prevNode && prevNode->val >= root->val) return false;
    prevNode = root;
    return isValidBST(root->right, prevNode);
}

bool isValidBST(TreeNode* root) {
    TreeNode* prevNode = nullptr;
    return isValidBST(root, prevNode);
}

#include "assert.hpp"

int main() {
    TreeNode *root;
    
    root = TreeNode::fromStr("2, 1, 3");
    ASSERT_TRUE(isValidBST(root));

    root = TreeNode::fromStr("5,1,4,null,null,3,6");
    ASSERT_FALSE(isValidBST(root));

    root = TreeNode::fromStr("10, 5, 15, null, null, 6, 20");
    ASSERT_FALSE(isValidBST(root));
}