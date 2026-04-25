#include "nodes.hpp"

TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
	if (!root || root == p || root == q) return root;
	TreeNode* left = lowestCommonAncestor(root->left, p, q);
	TreeNode* right = lowestCommonAncestor(root->right, p, q);
	return left && right ? root : left ? left : right;
}

#include "assert.hpp"

int main() {
    TreeNode *root, *p, *q, *lca;

    root = TreeNode::fromStr("3,5,1,6,2,0,8,null,null,7,4");
    p = root->left;   // Node with value 5
    q = root->right;  // Node with value 1
    lca = lowestCommonAncestor(root, p, q);
    ASSERT_EQ(lca->val, 3);

    root = TreeNode::fromStr("3,5,1,6,2,0,8,null,null,7,4");
    p = root->left;               // Node with value 5
    q = root->left->right->right; // Node with value 4
    lca = lowestCommonAncestor(root, p, q);
    ASSERT_EQ(lca->val, 5);
}