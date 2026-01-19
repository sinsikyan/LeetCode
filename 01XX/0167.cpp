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
    vector<int> nums1 = {2, 7, 11, 15};
    int target1 = 9;
    ASSERT_EQ(twoSum(nums1, target1), vector<int>({1, 2}));

    vector<int> nums2 = {2, 3, 4};
    int target2 = 6;
    ASSERT_EQ(twoSum(nums2, target2), vector<int>({1, 3}));

    vector<int> nums3 = {-1, 0};
    int target3 = -1;
    ASSERT_EQ(twoSum(nums3, target3), vector<int>({1, 2}));

    return 0;
}