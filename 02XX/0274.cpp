#include <vector>
using namespace std;

int hIndex(vector<int>& citations) {
    // mark: count no. of paper that has citation equals to the index
	int len=int(citations.size());
	vector<int> mark (len+1,0);
	for(int c: citations){
        // the min function is to fit papers which have no of citations that is larger than the size of mark 
		mark[min(c,len)]+=1;
	}

    // s is sum
    // iterate from back of mark to front
    // iterate until h>s
	int s=mark[len];
	int h=len;
	while(h>s){
		h-=1;
		s+=mark[h];
	}
	return h;
}

#include "assert.hpp"

int main() {
    {
        vector<int> citations = {3,0,6,1,5};
        ASSERT_EQ(hIndex(citations), 3);
    }
    {
        vector<int> citations = {1,3,1};
        ASSERT_EQ(hIndex(citations), 1);
    }
    {
        vector<int> citations = {0,0,0};
        ASSERT_EQ(hIndex(citations), 0);
    }
    {
        vector<int> citations = {10,8,5,4,3};
        ASSERT_EQ(hIndex(citations), 4);
    }
    {
        vector<int> citations = {25,8,5,3,3};
        ASSERT_EQ(hIndex(citations), 3);
    }
    return 0;
}