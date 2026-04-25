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

#include "0173.hpp"