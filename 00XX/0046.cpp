#include <vector>
using namespace std;

void algo(vector<int>& current, vector<bool>& used, vector<int>& nums, vector<vector<int>>& result) {
    if (current.size()==nums.size()) {
        result.push_back(current);
        return;
    }
    for (int i=0; i<nums.size(); i++) {
        if (used[i]) continue;
        current.push_back(nums[i]);
        used[i]=true;
        algo(current, used, nums, result);
        current.pop_back();
        used[i]=false;
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    vector<int> current;
    vector<bool> used(nums.size(), false);
    vector<vector<int>> result;
    algo(current, used, nums, result);
    return result;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {1,2,3};
        vector<vector<int>> expected = {
            {1,2,3},{1,3,2},
            {2,1,3},{2,3,1},
            {3,1,2},{3,2,1}
        };
        ASSERT_EQ(permute(nums), expected);
    }
    {
        vector<int> nums = {0,1};
        vector<vector<int>> expected = {
            {0,1},{1,0}
        };
        ASSERT_EQ(permute(nums), expected);
    }
    {
        vector<int> nums = {1};
        vector<vector<int>> expected = {
            {1}
        };
        ASSERT_EQ(permute(nums), expected);
    }
    return 0;
}