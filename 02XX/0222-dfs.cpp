#include "nodes.hpp"

int countNodes(TreeNode* root) {
	if (!root) return 0;
	return 1 +countNodes(root->left) +countNodes(root->right);
}

#include "0222.hpp"