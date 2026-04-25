#include "nodes.hpp"
using namespace std;

bool comp(TreeNode* a, TreeNode* b) {
    if (!a && !b) return true;
    if (!a || !b) return false;
    if (a->val != b->val) return false;
    return comp(a->left, b->right) && comp(a->right, b->left);
}

bool isSymmetric(TreeNode* root) {
    if (!root) return true;
    return comp(root->left, root->right);
}

#include "assert.hpp"

int main() {
    TreeNode *root;

    root = TreeNode::fromStr("1,2,2,3,4,4,3");
    ASSERT_TRUE(isSymmetric(root));

    root = TreeNode::fromStr("1,2,2,null,3,null,3");
    ASSERT_FALSE(isSymmetric(root));
}
