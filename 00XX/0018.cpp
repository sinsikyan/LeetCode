#include <vector>
#include <algorithm>
#include <set>
using namespace std;

vector<vector<int>> fourSum(vector<int>& nums, int target) {
    vector<vector<int>> res;
    sort(nums.begin(), nums.end());

    for (int i = 0; i < nums.size(); i++) {
        if (i > 0 && nums[i] == nums[i-1]) continue; // skip duplicate i
        for (int j = i+1; j < nums.size(); j++) {
            if (j > i+1 && nums[j] == nums[j-1]) continue; // skip duplicate j
            int l = j+1, r = nums.size()-1;

            while (l < r) {
                long long sum = (long long)nums[i] + nums[j] + nums[l] + nums[r];
                if (sum < target) l++;
                else if (sum > target) r--;
                else {
                    res.push_back({nums[i], nums[j], nums[l], nums[r]});
                    while (l < r && nums[l] == res.back()[2]) l++; // skip duplicate l
                    while (l < r && nums[r] == res.back()[3]) r--; // skip duplicate r
                }
            }
        }
    }
    return res;
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    vector<vector<int>> answer;
    
    nums = {1,0,-1,0,-2,2};
    answer = {{-2,-1,1,2}, {-2,0,0,2}, {-1,0,0,1}};
    ASSERT_EQ_SET(fourSum(nums,0), answer);

    nums = {2,2,2,2,2};
    answer = {{2,2,2,2}};
    ASSERT_EQ_SET(fourSum(nums,8), answer);
}