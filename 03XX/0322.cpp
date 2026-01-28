#include <vector>
#include <climits>
using namespace std;

int coinCharge_algo(vector<int>& coins, int amount, vector<int>& dp) {
    if (amount == 0) return 0;
    if (dp[amount] != 0) return dp[amount];

    int minCoins = INT_MAX;
    for (int coin: coins) {
        if (amount % coin == 0) {
            minCoins = min(minCoins, amount/coin);
            continue;
        }
        if (amount > coin) {
            int temp = coinCharge_algo(coins, amount-coin, dp);
            if (temp != -1) minCoins = min(minCoins, 1+temp);
        }
    }
    dp[amount] = minCoins==INT_MAX? -1: minCoins;
    return dp[amount];
}

int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(10000+1);
    return coinCharge_algo(coins, amount, dp);
    return dp[0];
}

#include "assert.hpp"

int main() {
    vector<int> coins;

    coins = {186,419,83,408};
    ASSERT_EQ(coinChange(coins, 6249), 20);

    coins = {1,2,5};
    ASSERT_EQ(coinChange(coins, 11), 3);
    
    coins = {2};
    ASSERT_EQ(coinChange(coins, 3), -1);

    coins = {1};
    ASSERT_EQ(coinChange(coins, 0), 0);
}