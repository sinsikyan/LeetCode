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
    vector<int> nums1 = {2,3,1,2,4,3};
    int target1 = 7;
    ASSERT_EQ(minSubArrayLen(target1, nums1), 2);

    vector<int> nums2 = {1,4,4};
    int target2 = 4;
    ASSERT_EQ(minSubArrayLen(target2, nums2), 1);

    vector<int> nums3 = {1,1,1,1,1,1,1,1};
    int target3 = 11;
    ASSERT_EQ(minSubArrayLen(target3, nums3), 0);

    vector<int> nums4 = {1,2,3,4,5};
    int target4 = 15;
    ASSERT_EQ(minSubArrayLen(target4, nums4), 5);

    vector<int> nums5 = {5,1,3,5,10,7,4,9,2,8};
    int target5 = 15;
    ASSERT_EQ(minSubArrayLen(target5, nums5), 2);

    return 0;
}