#include <vector>
using namespace std;

void moveZeroes(vector<int>& nums) {
    int fast =0, slow =0;
    
    while (fast < nums.size()) {
        if (nums[fast]==0) {
            fast +=1;
        } else {
            nums[slow] = nums[fast];
            fast +=1;
            slow +=1;
        }
    }

    for (int i=slow; i<nums.size(); i++) nums[i]=0;
}

#include "assert.hpp"

int main() {
    vector<int> nums, answer;

    nums = {0,1,0,3,12};
    moveZeroes(nums);
    answer = {1,3,12,0,0};
    ASSERT_EQ(nums, answer);

    nums = {0};
    moveZeroes(nums);
    answer = {0};
    ASSERT_EQ(nums, answer);

    nums = {0,0,1};
    moveZeroes(nums);
    answer = {1,0,0};
    ASSERT_EQ(nums, answer);
}