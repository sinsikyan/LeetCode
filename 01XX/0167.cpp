#include <vector>
using namespace std;

vector<int> twoSum(vector<int>& numbers, int target) {
	int b = numbers.size()-1;
	int f = 0;
	while(f<b){
		int sum=numbers[b]+numbers[f];

		if(sum==target){
			return {f+1,b+1};
		}else{
			if(sum>target){
				b--;
			}else{
				f++;
			}
		}
	}
	return {0,0};
}

#include "assert.hpp"

int main() {
	vector<int> nums, expected;

    nums = {2, 7, 11, 15};
    expected = {1, 2};
    ASSERT_EQ(twoSum(nums, 9), expected);

    nums = {2, 3, 4};
    expected = {1, 3};
    ASSERT_EQ(twoSum(nums, 6), expected);

    nums = {-1, 0};
    expected = {1, 2};
    ASSERT_EQ(twoSum(nums, -1), expected);
}