#include <vector>
#include <numeric>
using namespace std;

int candy(vector<int>& ratings) {
	int n=ratings.size();
	vector<int> v(n,1);
	for(int i=1;i<n;i++){
		if(ratings[i]>ratings[i-1]){
			v[i]=v[i-1]+1;
		}
	}
	for(int i=n-1;i>0;i--){
		if(ratings[i]<ratings[i-1]){
			v[i-1]=max(v[i-1],v[i]+1);
		}
	}
	return accumulate(v.begin(),v.end(),0);
}

#include "assert.hpp"

int main() {
    {
        vector<int> ratings = {1, 0, 2};
        ASSERT_EQ(candy(ratings), 5);
    }
    {
        vector<int> ratings = {1, 2, 2};
        ASSERT_EQ(candy(ratings), 4);
    }
    return 0;
}