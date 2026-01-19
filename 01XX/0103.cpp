#include <vector>
#include <queue>
#include <algorithm>
#include "nodes.hpp"
using namespace std;

vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
	if (!root) return vector<vector<int>> {};
	vector<vector<int>> ans;
	queue<TreeNode*> level;

	level.push(root);
	while (!level.empty()) {
		int size =level.size();
		vector<int> vals;
		for (int i=0; i<size; i++) {
			vals.push_back(level.front()->val);
			if (level.front()->left) level.push(level.front()->left);
			if (level.front()->right) level.push(level.front()->right);
			level.pop();
		}
		ans.push_back(vals);
	}

	for (int i=0; i<ans.size(); i++)
		if (i%2) reverse(ans[i].begin(), ans[i].end());
	return ans;
}

#include "assert.hpp"

int main() {
    {
        TreeNode* root = new TreeNode(3);
        root->left = new TreeNode(9);
        root->right = new TreeNode(20);
        root->right->left = new TreeNode(15);
        root->right->right = new TreeNode(7);
        vector<vector<int>> expected = {{3}, {20, 9}, {15, 7}};
        ASSERT_EQ(zigzagLevelOrder(root), expected);
    }
    {
        TreeNode* root = new TreeNode(1);
        root->left = new TreeNode(2);
        root->right = new TreeNode(3);
        root->left->left = new TreeNode(4);
        root->left->right = new TreeNode(5);
        root->right->right = new TreeNode(6);
        vector<vector<int>> expected = {{1}, {3, 2}, {4, 5, 6}};
        ASSERT_EQ(zigzagLevelOrder(root), expected);
    }
    return 0;
}