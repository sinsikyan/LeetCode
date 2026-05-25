#include <vector>
#include <algorithm>
#include <cmath>
#include <climits>
using namespace std;

int threeSumClosest(vector<int>& nums, int target) {
    sort(nums.begin(), nums.end());
    int best = nums[0]+nums[1]+nums[2];

    for (int i=0; i<nums.size(); i++) {
        if (i>0 && nums[i] == nums[i-1]) continue;
        int l=i+1, r=nums.size()-1;

        while(l<r) {
            int sum = nums[i]+nums[l]+nums[r];
            if (abs(target-sum) < abs(target-best)) best=sum;

            if (sum<target) l++;
            if (sum>target) r--;
            if (sum==target) return target;
        }
    }
    return best;
}

#include "assert.hpp"

int main() {
    vector<int> nums;
    
    nums = {-1,2,1,-4};
    ASSERT_EQ(threeSumClosest(nums, 1), 2);

    nums = {0,0,0};
    ASSERT_EQ(threeSumClosest(nums, 1), 0);

    nums = {1,1,1,1};
    ASSERT_EQ(threeSumClosest(nums, 0), 3);

    nums = {10,20,30,40,50,60,70,80,90};
    ASSERT_EQ(threeSumClosest(nums, 1), 60);

    nums = {0,1,2};
    ASSERT_EQ(threeSumClosest(nums, 3), 3);
}