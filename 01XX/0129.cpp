#include "nodes.hpp"

int dfs(TreeNode* node, int currentSum) {
	if (!node) return 0;

	currentSum = currentSum * 10 + node->val;

	// If it's a leaf node, return the current path sum
	if (!node->left && !node->right) return currentSum;

	// Recurse on left and right subtrees
	return dfs(node->left, currentSum) + dfs(node->right, currentSum);
}

int sumNumbers(TreeNode* root) {
	return dfs(root, 0);
}

#include "assert.hpp"

int main() {
    TreeNode* root;

    root = TreeNode::fromStr("1,2,3");
    ASSERT_EQ(sumNumbers(root), 25); // 12 + 13 = 25

    root = TreeNode::fromStr("4,9,0,5,1");
    ASSERT_EQ(sumNumbers(root), 1026); // 495 + 491 + 40 = 1026
    
    root = nullptr;
    ASSERT_EQ(sumNumbers(root), 0);

}