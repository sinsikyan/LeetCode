#include "nodes.hpp"
#include <algorithm>
using namespace std;

TreeNode* invertTree(TreeNode* root) {
	if(!root) return nullptr;
	swap(root->left, root->right);
	invertTree(root->left);
	invertTree(root->right);
	return root;
}

#include "assert.hpp"

int main() {
    TreeNode* root = TreeNode::fromStr("4,2,7,1,3,6,9");
    TreeNode* expected = TreeNode::fromStr("4,7,2,9,6,3,1");
    ASSERT_CLONE(invertTree(root), expected);

    root = new TreeNode(2, new TreeNode(1), new TreeNode(3));
    expected = new TreeNode(2, new TreeNode(3), new TreeNode(1));
    ASSERT_CLONE(invertTree(root), expected);

    root = nullptr;
    expected = nullptr;
    ASSERT_CLONE(invertTree(root), expected);
    
    root = new TreeNode(1);
    expected = new TreeNode(1);
    ASSERT_CLONE(invertTree(root), expected);
}