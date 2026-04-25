#include <vector>
#include <unordered_map>
#include <random>
using namespace std;

class RandomizedSet {
public:
    vector<int> nums;
    unordered_map<int, int> mp;
    std::mt19937 gen; // Mersenne Twister RNG
    std::uniform_int_distribution<> dis;

    RandomizedSet() : gen(std::random_device{}()) {}

    bool insert(int val) {
        if (mp.count(val)) return false;
        nums.push_back(val);
        mp[val] = nums.size() - 1;
        return true;
    }

    bool remove(int val) {
        if (!mp.count(val)) return false;
        int idx = mp[val];
        int last = nums.back();
        nums[idx] = last;
        mp[last] = idx;
        nums.pop_back();
        mp.erase(val);
        return true;
    }

    int getRandom() {
        dis = std::uniform_int_distribution<>(0, nums.size() - 1);
        return nums[dis(gen)];
    }
};


#include "assert.hpp"

int main() {
    RandomizedSet randomizedSet;
    ASSERT_TRUE(randomizedSet.insert(1)); // Inserts 1 to the set. Returns true as 1 was inserted successfully.
    ASSERT_FALSE(randomizedSet.remove(2)); // Returns false as 2 does not exist in the set.
    ASSERT_TRUE(randomizedSet.insert(2)); // Inserts 2 to the set, returns true. Set now contains [1,2].
    int rand1 = randomizedSet.getRandom(); // getRandom should return either 1 or 2 randomly.
    ASSERT_TRUE(rand1 == 1 || rand1 == 2);
    ASSERT_TRUE(randomizedSet.remove(1)); // Removes 1 from the set, returns true. Set now contains [2].
    ASSERT_FALSE(randomizedSet.insert(2)); // 2 was already in the set, so return false.
    int rand2 = randomizedSet.getRandom(); // Since 2 is the only number in the set, getRandom always return 2.
    ASSERT_EQ(rand2, 2);
}