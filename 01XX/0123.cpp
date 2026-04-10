#include <vector>
#include <climits>
using namespace std;

int maxProfit(vector<int>& prices) {
    int buy1 = INT_MIN, sell1 = 0;
    int buy2 = INT_MIN, sell2 = 0;

    for (int p : prices) {
        buy1  = max(buy1, -p);       // first buy
        sell1 = max(sell1, buy1 + p); // first sell
        buy2  = max(buy2, sell1 - p); // second buy
        sell2 = max(sell2, buy2 + p); // second sell
    }
    return sell2;
}

#include "assert.hpp"

int main() {
    vector<int> prices;

    prices = {2,1,4,5,2,9,7};
    ASSERT_EQ(maxProfit(prices), 11);

    prices = {3,3,5,0,0,3,1,4};
    ASSERT_EQ(maxProfit(prices), 6);

    prices = {1,2,3,4,5};
    ASSERT_EQ(maxProfit(prices), 4);

    prices = {7,6,4,3,1};
    ASSERT_EQ(maxProfit(prices), 0);
}