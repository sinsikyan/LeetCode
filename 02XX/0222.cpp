#include "nodes.hpp"

int countNodes(TreeNode* root) {
	if (!root) return 0;
	return 1 +countNodes(root->left) +countNodes(root->right);
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->left = new TreeNode(4);
        root->left->right = new TreeNode(5);
        root->right->left = new TreeNode(6);
        ASSERT_EQ(countNodes(root), 6);
    }
    {
        TreeNode* root = nullptr;
        ASSERT_EQ(countNodes(root), 0);
    }
    {
        TreeNode* root = new TreeNode(1);
        ASSERT_EQ(countNodes(root), 1);
    }
    return 0;
}