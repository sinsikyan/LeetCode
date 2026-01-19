#include <vector>
using namespace std;

int maxProfit(vector<int>& prices) {
	int profit =0;

	if (prices.size()<2) return 0;

	for(int i=0;i<prices.size()-1;i++){
		if(prices[i]<prices[i+1]) profit+=prices[i+1]-prices[i];
	}

	return profit;
}

#include "assert.hpp"

int main() {
    {
        vector<int> prices = {7,1,5,3,6,4};
        ASSERT_EQ(maxProfit(prices), 7);
    }
    {
        vector<int> prices = {1,2,3,4,5};
        ASSERT_EQ(maxProfit(prices), 4);
    }
    {
        vector<int> prices = {7,6,4,3,1};
        ASSERT_EQ(maxProfit(prices), 0);
    }
    {
        vector<int> prices = {1,2};
        ASSERT_EQ(maxProfit(prices), 1);
    }
    {
        vector<int> prices = {2,4,1};
        ASSERT_EQ(maxProfit(prices), 2);
    }
    {
        vector<int> prices = {3,2,6,5,0,3};
        ASSERT_EQ(maxProfit(prices), 7);
    }
    return 0;
}