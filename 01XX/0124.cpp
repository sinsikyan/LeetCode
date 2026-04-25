#include "nodes.hpp"
#include <algorithm>
using namespace std;

int dfs(TreeNode* root, int& res) {
	if (!root) return 0;
	int left = max(0, dfs(root->left, res));
	int right = max(0, dfs(root->right, res));

	res = max(res, left + right + root->val);
	return max(left, right) + root->val;
}
int maxPathSum(TreeNode* root) {
    int res = -1e9;
	dfs(root, res);
	return res;
}

#include "assert.hpp"

int main() {
    TreeNode* root;

    root = TreeNode::fromStr("1, 2, 3");
    ASSERT_EQ(maxPathSum(root), 6); // 2 + 1 + 3 = 6    
    
    root = TreeNode::fromStr("-10, 9, 20, null, null, 15, 7");
    ASSERT_EQ(maxPathSum(root), 42); // 15 + 20 + 7 = 42

    root = new TreeNode(-3);
    ASSERT_EQ(maxPathSum(root), -3); // Only one node
}