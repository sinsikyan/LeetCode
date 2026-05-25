#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> threeSum(vector<int>& nums) {
	sort(nums.begin(),nums.end());
	vector<vector<int>> ans;

	for(int i=0;i<nums.size();i++){
		if( i>0 && nums[i]==nums[i-1] ) continue;	// skip duplicates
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
	vector<int> nums;
	vector<vector<int>> expected;

    nums = {-1, 0, 1, 2, -1, -4};
	expected = {{{-1, -1, 2}, {-1, 0, 1}}};
    ASSERT_EQ(threeSum(nums), expected);

    nums = {};
	expected = {};
    ASSERT_EQ(threeSum(nums), expected);

    nums = {0};
	expected = {};
    ASSERT_EQ(threeSum(nums), expected);

    nums = {0, 0, 0, 0};
	expected = {{0, 0, 0}};
    ASSERT_EQ(threeSum(nums), expected);

    nums = {-2,0,1,1,2};
	expected = {{-2,0,2}, {-2,1,1}};
    ASSERT_EQ(threeSum(nums), expected);
}