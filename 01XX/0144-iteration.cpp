#include <stack>
#include "nodes.hpp"

vector<int> preorderTraversal(TreeNode* root) {
    if (root==nullptr) return {};
    stack<TreeNode*> st;
    st.push(root);
    vector<int> preorder;
    while(!st.empty()) {
        TreeNode *ptr = st.top();
        st.pop();
        preorder.push_back(ptr->val);
        if (ptr->right) st.push(ptr->right);
        if (ptr->left) st.push(ptr->left);
    }
    return preorder;
}

#include "0144.hpp"