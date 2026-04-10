#include <vector>
#include "nodes.hpp"
using namespace std;

void algo(
    TreeNode*& node, 
    vector<int>& nums,
    int s, int e
) {
    if (s==e) {
        node = nullptr;
        return;
    }
    int mid = (s+e)/2;
    node = new TreeNode(nums[mid]);
    algo(node->left, nums, s, mid);
    algo(node->right, nums, mid+1, e);
}

TreeNode* sortedArrayToBST(vector<int>& nums) {
    TreeNode* root;
    algo(root, nums, 0, nums.size());
    return root;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {-10,-3,0,5,9};
        TreeNode* expected = new TreeNode(0,
            new TreeNode(-3,
                new TreeNode(-10),
                nullptr
            ),
            new TreeNode(9,
                new TreeNode(5),
                nullptr
            )
        );
        ASSERT_CLONE(sortedArrayToBST(nums), expected);
    }
    {
        vector<int> nums = {1,3};
        TreeNode* expected = new TreeNode(3,
            new TreeNode(1),
            nullptr
        );
        ASSERT_CLONE(sortedArrayToBST(nums), expected);
    }
    return 0;
}