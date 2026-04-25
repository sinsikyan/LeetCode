#include <vector>
using namespace std;

int trap(vector<int>& height) {
    int left = 0, right = height.size() - 1;
    int left_max = 0, right_max = 0;
    int total = 0;
    while (left < right) {
        if (height[left] < height[right]) {
            if (height[left] >= left_max)
                left_max = height[left];
            else
                total += left_max - height[left];
            left++;
        } else {
            if (height[right] >= right_max)
                right_max = height[right];
            else
                total += right_max - height[right];
            right--;
        }
    }
    return total;
}

#include "assert.hpp"

int main() {
	vector<int> height;

	height = {0,1,0,2,1,0,1,3,2,1,2,1};
	ASSERT_EQ(trap(height), 6);

	height = {4,2,0,3,2,5};
	ASSERT_EQ(trap(height), 9);
}