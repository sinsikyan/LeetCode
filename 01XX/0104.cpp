#include "nodes.hpp"
#include <algorithm>
using namespace std;

int maxDepth(TreeNode* node) {
	if (!node) return 0;
	return 1+max( maxDepth(node->left), maxDepth(node->right) );
}

#include "assert.hpp"

int main() {
    TreeNode *root;

    root = TreeNode::fromStr("3, 9, 20, null, null, 15, 7");
    ASSERT_EQ(maxDepth(root), 3);

    root = TreeNode::fromStr("1, null, 2");
    ASSERT_EQ(maxDepth(root), 2);

    root = nullptr;
    ASSERT_EQ(maxDepth(root), 0);
}