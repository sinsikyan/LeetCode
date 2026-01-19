#include <vector>
using namespace std;

int trap(vector<int>& height) {
	int total=0, n=height.size();
	int vol=0, ptr=height[0];
	for(int i=1;i<n;i++){
		if(height[i]>=ptr){
			ptr=height[i];
			total+=vol;
			vol=0;
		}else{
			vol+=ptr-height[i];
		}
	}
	vol=0, ptr=height[n-1];
	for(int i=n-2;i>-1;i--){
		if(height[i]>ptr){
			ptr=height[i];
			total+=vol;
			vol=0;
		}else{
			vol+=ptr-height[i];
		}
	}
	return total;
}

#include "assert.hpp"

int main() {
    {
        vector<int> height = {0,1,0,2,1,0,1,3,2,1,2,1};
        ASSERT_EQ(trap(height), 6);
    }
    {
        vector<int> height = {4,2,0,3,2,5};
        ASSERT_EQ(trap(height), 9);
    }
    return 0;
}