#include <vector>
#include "nodes.hpp"
using namespace std;

class BSTIterator {
    vector<int> ans;
    int ind = 0;

    void inorder(TreeNode* root) {
        if (!root) return;
        inorder(root->left);
        ans.push_back(root->val);
        inorder(root->right);
    }
public:
    BSTIterator(TreeNode* root) {
        inorder(root);
    }

    int next() {return ans[ind++];}

    bool hasNext() {return ind < ans.size();}
};

#include "assert.hpp"

int main() {
    {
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
    }
    return 0;
}