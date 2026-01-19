#include "nodes.hpp"

bool hasPathSum(TreeNode* root, int targetSum) {
	if (!root) return false;
	if (root->val==targetSum and !root->left and !root->right) return true;
	return hasPathSum(root->left, targetSum-root->val) or hasPathSum(root->right, targetSum-root->val);
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(5);
        root->left = new TreeNode(4);
        root->right = new TreeNode(8);
        root->left->left = new TreeNode(11);
        root->left->left->left = new TreeNode(7);
        root->left->left->right = new TreeNode(2);
        root->right->left = new TreeNode(13);
        root->right->right = new TreeNode(4);
        root->right->right->right = new TreeNode(1);
        int targetSum = 22;
        ASSERT_TRUE(hasPathSum(root, targetSum));
    }
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        int targetSum = 5;
        ASSERT_FALSE(hasPathSum(root, targetSum));
    }
    {
        TreeNode* root = nullptr;
        int targetSum = 0;
        ASSERT_FALSE(hasPathSum(root, targetSum));
    }
    return 0;
}