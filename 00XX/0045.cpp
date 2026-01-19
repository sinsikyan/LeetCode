#include <vector>
using namespace std;

int jump(vector<int>& nums) {
	int l=0,r=0,jump=0,count=0;

	while(r<nums.size()-1){
		for(int i=l;i<=r;i++){
			jump=max(jump,i+nums[i]);
		}
		count++;
		l=r+1;
		r=jump;
	}
	return count;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {2,3,1,1,4};
        ASSERT_EQ(jump(nums), 2);
    }
    {
        vector<int> nums = {2,3,0,1,4};
        ASSERT_EQ(jump(nums), 2);
    }
    {
        vector<int> nums = {0};
        ASSERT_EQ(jump(nums), 0);
    }
    {
        vector<int> nums = {1,2,1,1,1};
        ASSERT_EQ(jump(nums), 3);
    }
    {
        vector<int> nums = {2,1};
        ASSERT_EQ(jump(nums), 1);
    }
    return 0;
}