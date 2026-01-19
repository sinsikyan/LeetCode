#include <vector>
#include <numeric>
using namespace std;

int canCompleteCircuit(std::vector<int>& gas, std::vector<int>& cost) {
	int totalGas = std::accumulate(gas.begin(), gas.end(), 0);
	int totalCost = std::accumulate(cost.begin(), cost.end(), 0);

	// Not enough gas to complete the circuit
	if (totalGas < totalCost) return -1; 
	
	int start = 0, balance = 0;
	for (int i = 0; i < gas.size(); ++i) {
		balance += gas[i] - cost[i];
		if (balance < 0) {
			start = i + 1;
			balance = 0; // Reset balance
		}
	}
	
	return start;
}

#include "assert.hpp"

int main() {
    {
        vector<int> gas = {1, 2, 3, 4, 5};
        vector<int> cost = {3, 4, 5, 1, 2};
        ASSERT_EQ(canCompleteCircuit(gas, cost), 3);
    }
    {
        vector<int> gas = {2, 3, 4};
        vector<int> cost = {3, 4, 3};
        ASSERT_EQ(canCompleteCircuit(gas, cost), -1);
    }
    return 0;
}