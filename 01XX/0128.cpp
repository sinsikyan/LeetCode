#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

int longestConsecutive(vector<int>& nums) {
	int n = nums.size();
	if(n==0)
	  return 0;
	int longest = 1;
	int last = INT_MIN;
	
	int count = 0;
	sort(nums.begin(),nums.end());
	for(int i=0;i<n;i++)
	{
		if(last == nums[i]-1)
		{
			count++;
			last = nums[i];
		}
		else if(last != nums[i])
		{
			count =1;
			last = nums[i];
		}
		longest  = max(count,longest);
	}
	return longest;
}

#include "assert.hpp"

int main() {
    {
        vector<int> nums = {100, 4, 200, 1, 3, 2};
        ASSERT_EQ(longestConsecutive(nums), 4);
    }
    {
        vector<int> nums = {0, 3, 7, 2, 5, 8, 4, 6, 0, 1};
        ASSERT_EQ(longestConsecutive(nums), 9);
    }
    {
        vector<int> nums = {};
        ASSERT_EQ(longestConsecutive(nums), 0);
    }
    {
        vector<int> nums = {1,2,0,1};
        ASSERT_EQ(longestConsecutive(nums), 3);
    }
    return 0;
}