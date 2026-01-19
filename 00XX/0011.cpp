#include <vector>
#include <climits>
using namespace std;

int maxArea(vector<int>& height) {
	int left=0,right=height.size()-1;
	int minHeight=INT_MAX,maxVol=0;

	while(left<right){
		minHeight=min(height[left],height[right]);
		maxVol=max(maxVol,minHeight*(right-left));
		height[left]<height[right] ? left++:right--;
	}
	return maxVol;
}

#include "assert.hpp"

int main() {
    vector<int> heights1 = {1,8,6,2,5,4,8,3,7};
    ASSERT_EQ(maxArea(heights1), 49);

    vector<int> heights2 = {1,1};
    ASSERT_EQ(maxArea(heights2), 1);

    vector<int> heights3 = {4,3,2,1,4};
    ASSERT_EQ(maxArea(heights3), 16);

    vector<int> heights4 = {1,2,1};
    ASSERT_EQ(maxArea(heights4), 2);

    return 0;
}