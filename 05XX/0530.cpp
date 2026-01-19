#include <climits>
#include <algorithm>
#include "nodes.hpp"
using namespace std;

void inorder(TreeNode* root, TreeNode*& prev, int& absd) {
    if (!root) return;
    inorder(root->left, prev, absd);
    if (prev) {
        absd = min(absd, root->val - prev->val);
    }
    prev = root;
    inorder(root->right, prev, absd);
}

int getMinimumDifference(TreeNode* root) {
    TreeNode* prev = nullptr;
    int absd = INT_MAX;
    inorder(root, prev, absd);
    return absd;
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(1);
        root->right = new TreeNode(3);
        root->right->left = new TreeNode(2);
        ASSERT_EQ(getMinimumDifference(root), 1);
    }
    {
        TreeNode* root = new TreeNode(236);
        root->left = new TreeNode(104);
        root->right = new TreeNode(701);
        root->left->right = new TreeNode(227);
        root->right->right = new TreeNode(911);
        ASSERT_EQ(getMinimumDifference(root), 9);
    }
}