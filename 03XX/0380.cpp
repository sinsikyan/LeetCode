#include <unordered_set>
#include <cstdlib>
using namespace std;

class RandomizedSet {
public:
    unordered_set<int> hashset;

    RandomizedSet(){

    }
    
    bool insert(int val) {
        auto re=hashset.insert(val);
        return re.second;
    }
    
    bool remove(int val) {
        return hashset.erase(val);
    }
    
    int getRandom() {
        auto it = hashset.begin();
        advance(it, rand() % hashset.size());
        
        return *it;
    }
};

#include "assert.hpp"

int main() {
    {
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
    return 0;
}