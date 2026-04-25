#include <vector>
#include <climits>
using namespace std;

int minSubArrayLen(int target, vector<int>& nums) {
	int sum=0;
	int mini=INT_MAX;
	int i=0,j=0;
	
	while(j<nums.size()){
		sum+=nums[j];
		
		while(sum>=target){
			mini=min(mini,(j-i+1));
			sum-=nums[i];
			i++;
		}
		j++;
	}
	
	return mini==INT_MAX?0:mini;
}

#include "assert.hpp"

int main() {
    vector<int> nums = {2,3,1,2,4,3};
    ASSERT_EQ(minSubArrayLen(7, nums), 2);

    nums = {1,4,4};
    ASSERT_EQ(minSubArrayLen(4, nums), 1);

    nums = {1,1,1,1,1,1,1,1};
    ASSERT_EQ(minSubArrayLen(11, nums), 0);

    nums = {1,2,3,4,5};
    ASSERT_EQ(minSubArrayLen(15, nums), 5);

    nums = {5,1,3,5,10,7,4,9,2,8};
    ASSERT_EQ(minSubArrayLen(15, nums), 2);
}