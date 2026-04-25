#include <vector>
#include <climits>
using namespace std;

int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1); // Initialize with a large number
    dp[0] = 0; // Base case: 0 coins needed for amount 0

    for (int a = 1; a <= amount; ++a) {
        for (int coin : coins) {
            if (coin <= a) {
                dp[a] = min(dp[a], dp[a - coin] + 1);
            }
        }
    }

    return dp[amount] > amount ? -1 : dp[amount];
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