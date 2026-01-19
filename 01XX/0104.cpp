#include "nodes.hpp"
#include <algorithm>
using namespace std;

int maxDepth(TreeNode* node) {
	if (!node) return 0;
	return 1+max( maxDepth(node->left), maxDepth(node->right) );
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(3);
        root->left = new TreeNode(9);
        root->right = new TreeNode(20, new TreeNode(15), new TreeNode(7));
        ASSERT_EQ(maxDepth(root), 3);
    }
    {
        TreeNode* root = new TreeNode(1);
        root->right = new TreeNode(2);
        ASSERT_EQ(maxDepth(root), 2);
    }
    {
        TreeNode* root = nullptr;
        ASSERT_EQ(maxDepth(root), 0);
    }
    return 0;
}