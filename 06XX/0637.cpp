#include <vector>
#include <queue>
#include "nodes.hpp"
using namespace std;

vector<double> averageOfLevels(TreeNode* root) {
    vector<double> avgs;
    queue<TreeNode*> level;

    if (!root) return avgs; // Handle empty tree

    level.push(root);
    while (!level.empty()) {
        int size = level.size();
        double sum = 0; // Use double for sum
        for (int i = 0; i < size; i++) {
            TreeNode* node = level.front();
            sum += node->val;
            if (node->left) level.push(node->left);
            if (node->right) level.push(node->right);
            level.pop();
        }
        avgs.push_back(sum / size);
    }
    return avgs;
}

#include "assert.hpp"

int main() {
    TreeNode* root;
    vector<double> expected;

    root = TreeNode::fromStr("3, 9, 20, null, null, 15, 7");
    expected = {3.0, 14.5, 11.0};
    ASSERT_EQ(averageOfLevels(root), expected);

    root = TreeNode::fromStr("5, 6, 10");
    expected = {5.0, 8.0};
    ASSERT_EQ(averageOfLevels(root), expected);
}