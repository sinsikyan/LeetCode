#include "nodes.hpp"

vector<int> preorderTraversal(TreeNode* root) {
    if (root == nullptr) return {};
    vector<int> preorder;
    preorder.push_back(root->val);

    vector<int> left = preorderTraversal(root->left);
    vector<int> right = preorderTraversal(root->right);

    preorder.insert(preorder.end(), left.begin(), left.end());
    preorder.insert(preorder.end(), right.begin(), right.end());
    return preorder;
}

#include "0144.hpp"
