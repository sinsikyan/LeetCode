#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> threeSum(vector<int>& nums) {
	sort(nums.begin(),nums.end());
	vector<vector<int>> ans;

	for(int i=0;i<nums.size();i++){
		if( i>0 && nums[i]==nums[i-1] ) continue;

		int l=i+1, r=nums.size()-1;

		while(l<r){
			int sum3 = nums[i] + nums[l] + nums[r];
			if ( sum3>0 ){
				r-=1;
			}else if( sum3<0 ){
				l+=1;
			}else{
				ans.push_back({nums[i], nums[l], nums[r]});
				l+=1;
				while(nums[l]==nums[l-1] && l<r ) l+=1;
			}
		}
	}
	return ans;
}

#include "assert.hpp"

int main() {
    vector<int> nums1 = {-1, 0, 1, 2, -1, -4};
    ASSERT_EQ(threeSum(nums1), vector<vector<int>>({{-1, -1, 2}, {-1, 0, 1}}));

    vector<int> nums2 = {};
    ASSERT_EQ(threeSum(nums2), vector<vector<int>>({}));

    vector<int> nums3 = {0};
    ASSERT_EQ(threeSum(nums3), vector<vector<int>>({}));

    vector<int> nums4 = {0, 0, 0, 0};
    ASSERT_EQ(threeSum(nums4), vector<vector<int>>({{0, 0, 0}}));

    vector<int> nums5 = {-2,0,1,1,2};
    ASSERT_EQ(threeSum(nums5), vector<vector<int>>({{-2,0,2}, {-2,1,1}}));

    return 0;
}