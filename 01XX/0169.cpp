#include <vector>
using namespace std;

int majorityElement(vector<int>& nums) {
	int val;
	int count = 0;
	
	for (int num:nums){
		if (count ==0) val = num;
		if (val == num) count++;
		else count--;
	}
	return val;
}

#include "assert.hpp"

int main() {
    vector<int> nums = {3,2,3};
    ASSERT_EQ(majorityElement(nums), 3);

    nums = {2,2,1,1,1,2,2};
    ASSERT_EQ(majorityElement(nums), 2);
}