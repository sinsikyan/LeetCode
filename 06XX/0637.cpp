#include <vector>
#include <queue>
#include "nodes.hpp"
using namespace std;

vector<double> averageOfLevels(TreeNode* root) {
    vector<double> avgs;
    queue<TreeNode*> level;

    level.push(root);
    while (!level.empty()) {
        int size =level.size();
        int sum =0;
        for (int i=0; i<size; i++) {
            sum +=level.front()->val;
            if (level.front()->left) level.push(level.front()->left);
            if (level.front()->right) level.push(level.front()->right);
            level.pop();
        }
        avgs.push_back((double)sum /size);
    }
    return avgs;
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(3);
        root->left = new TreeNode(9);
        root->right = new TreeNode(20);
        root->right->left = new TreeNode(15);
        root->right->right = new TreeNode(7);
        vector<double> expected = {3.0, 14.5, 11.0};
        ASSERT_EQ(averageOfLevels(root), expected);
    }
    {
        TreeNode* root = new TreeNode(5);
        root->left = new TreeNode(6);
        root->right = new TreeNode(10);
        vector<double> expected = {5.0, 8.0};
        ASSERT_EQ(averageOfLevels(root), expected);
    }
    return 0;
}