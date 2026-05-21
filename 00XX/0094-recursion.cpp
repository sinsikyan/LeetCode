#include <stack>
#include "nodes.hpp"

void inorderTraversal(TreeNode* root, vector<int>& vec) {
    if (root==nullptr) return;
    inorderTraversal(root->left, vec);
    vec.push_back(root->val);
    inorderTraversal(root->right, vec);
}

vector<int> inorderTraversal(TreeNode* root) {
    vector<int> vec;
    inorderTraversal(root, vec);
    return vec;
}

#include "0094.hpp"