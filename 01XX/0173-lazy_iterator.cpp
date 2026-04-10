#include <stack>
#include "nodes.hpp"
using namespace std;

class BSTIterator {
    stack<TreeNode*> st;

    void pushLeft(TreeNode* node) {
        while (node) {
            st.push(node);
            node = node->left;
        }
    }

public:
    BSTIterator(TreeNode* root) {
        pushLeft(root);
    }

    int next() {
        TreeNode* node = st.top();
        st.pop();
        if (node->right) {
            pushLeft(node->right);
        }
        return node->val;
    }

    bool hasNext() {
        return !st.empty();
    }
};

#include "assert.hpp"

int main() {
    TreeNode* root = new TreeNode(7);
    root->left = new TreeNode(3);
    root->right = new TreeNode(15);
    root->right->left = new TreeNode(9);
    root->right->right = new TreeNode(20);

    BSTIterator* obj = new BSTIterator(root);
    ASSERT_EQ(obj->next(), 3);
    ASSERT_TRUE(obj->hasNext());
    ASSERT_EQ(obj->next(), 7);
    ASSERT_TRUE(obj->hasNext());
    ASSERT_EQ(obj->next(), 9);
    ASSERT_TRUE(obj->hasNext());
    ASSERT_EQ(obj->next(), 15);
    ASSERT_TRUE(obj->hasNext());
    ASSERT_EQ(obj->next(), 20);
    ASSERT_FALSE(obj->hasNext());
    return 0;
}