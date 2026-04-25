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
    TreeNode *root;
    vector<vector<int>> expected;

    root = TreeNode::fromStr("3, 9, 20, null, null, 15, 7");
    expected = {{3}, {20, 9}, {15, 7}};
    ASSERT_EQ(zigzagLevelOrder(root), expected);

    root = TreeNode::fromStr("1, 2, 3, 4, 5, null, 6");
    expected = {{1}, {3, 2}, {4, 5, 6}};
    ASSERT_EQ(zigzagLevelOrder(root), expected);
}