#include "nodes.hpp"

bool hasPathSum(TreeNode* root, int targetSum) {
	if (!root) return false;
	if (root->val==targetSum and !root->left and !root->right) return true;
	return hasPathSum(root->left, targetSum-root->val) or hasPathSum(root->right, targetSum-root->val);
}

#include "assert.hpp"

int main() {
    TreeNode *root;
    
    root = TreeNode::fromStr("5, 4, 8, 11, null, 13, 4, 7, 2, null, null, null, 1");
    ASSERT_TRUE(hasPathSum(root, 22));

    root = TreeNode::fromStr("1, 2, 3");
    ASSERT_FALSE(hasPathSum(root, 5));

    root = nullptr;
    ASSERT_FALSE(hasPathSum(root, 0));
}