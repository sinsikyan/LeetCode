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
	vector<int> nums;
	vector<vector<int>> expect;

    nums = {-1, 0, 1, 2, -1, -4};
	expect = {{{-1, -1, 2}, {-1, 0, 1}}};
    ASSERT_EQ(threeSum(nums), expect);

    nums = {};
	expect = {};
    ASSERT_EQ(threeSum(nums), expect);

    nums = {0};
	expect = {};
    ASSERT_EQ(threeSum(nums), expect);

    nums = {0, 0, 0, 0};
	expect = {{0, 0, 0}};
    ASSERT_EQ(threeSum(nums), expect);

    nums = {-2,0,1,1,2};
	expect = {{-2,0,2}, {-2,1,1}};
    ASSERT_EQ(threeSum(nums), expect);
}