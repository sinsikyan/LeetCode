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
    {
        TreeNode* root = new TreeNode(4, new TreeNode(2, new TreeNode(1), new TreeNode(3)),
                                         new TreeNode(7, new TreeNode(6), new TreeNode(9)));
        TreeNode* expected = new TreeNode(4, new TreeNode(7, new TreeNode(9), new TreeNode(6)),
                                             new TreeNode(2, new TreeNode(3), new TreeNode(1)));
        ASSERT_CLONE(invertTree(root), expected);
    }
    {
        TreeNode* root = new TreeNode(2, new TreeNode(1), new TreeNode(3));
        TreeNode* expected = new TreeNode(2, new TreeNode(3), new TreeNode(1));
        ASSERT_CLONE(invertTree(root), expected);
    }
    {
        TreeNode* root = nullptr;
        TreeNode* expected = nullptr;
        ASSERT_CLONE(invertTree(root), expected);
    }
    {
        TreeNode* root = new TreeNode(1);
        TreeNode* expected = new TreeNode(1);
        ASSERT_CLONE(invertTree(root), expected);
    }
    return 0;
}