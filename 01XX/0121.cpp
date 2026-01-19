#include <vector>
using namespace std;

int maxProfit(vector<int>& prices) {
	int profit = 0;
	int buy = 0;
	int sell = 1;
	
	while (sell<prices.size()){
		if (prices[buy]<prices[sell]){
			profit = max(profit, prices[sell]-prices[buy]);
		}else{
			buy = sell;
		}
		sell++;
	}
    return profit;
}

#include "assert.hpp"

int main() {
    {
        vector<int> prices = {7,1,5,3,6,4};
        ASSERT_EQ(maxProfit(prices), 5);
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
        ASSERT_EQ(maxProfit(prices), 4);
    }
    return 0;
}