#include <unordered_map>
#include <list>
using namespace std;

class LRUCache {
private:
    int capacity;
    list<pair<int, int>> cacheList;
    unordered_map<int, list<pair<int, int>>::iterator> cacheMap; 

public:
    LRUCache(int capacity) : capacity(capacity) {}

    int get(int key) {
        if (cacheMap.find(key) == cacheMap.end()) return -1;
        auto it = cacheMap[key];
        int value = it->second;
        cacheList.erase(it);
        cacheList.push_front({key, value});
        cacheMap[key] = cacheList.begin();
        return value;
    }

    void put(int key, int value) {
        if (cacheMap.find(key) != cacheMap.end()) {
            cacheList.erase(cacheMap[key]);
        } else if (cacheList.size() >= capacity) {
            int lruKey = cacheList.back().first;
            cacheList.pop_back();
            cacheMap.erase(lruKey);
        }
        cacheList.push_front({key, value});
        cacheMap[key] = cacheList.begin();
    }
};

#include "assert.hpp"

int main() {
    {
        LRUCache lruCache(2);
        lruCache.put(1, 1);
        lruCache.put(2, 2);
        ASSERT_EQ(lruCache.get(1), 1);       // returns 1
        lruCache.put(3, 3);                  // evicts key 2
        ASSERT_EQ(lruCache.get(2), -1);      // returns -1 (not found)
        lruCache.put(4, 4);                  // evicts key 1
        ASSERT_EQ(lruCache.get(1), -1);      // returns -1 (not found)
        ASSERT_EQ(lruCache.get(3), 3);       // returns 3
        ASSERT_EQ(lruCache.get(4), 4);       // returns 4
    }
    {
        LRUCache lruCache(1);
        lruCache.put(2, 1);
        ASSERT_EQ(lruCache.get(2), 1);       // returns 1
        lruCache.put(3, 2);                  // evicts key 2
        ASSERT_EQ(lruCache.get(2), -1);      // returns -1 (not found)
        ASSERT_EQ(lruCache.get(3), 2);       // returns 2
    }
    return 0;
}