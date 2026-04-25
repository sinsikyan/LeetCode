#include <vector>
#include <queue>
using namespace std;

vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
    vector<vector<int>> graph(numCourses);
    vector<int> degree(numCourses, 0);
    for (const auto& edge : prerequisites) {
        graph[edge[1]].push_back(edge[0]);
        degree[edge[0]]++;
    }

    queue<int> que;
    for (int i = 0; i < numCourses; ++i) {
        if (degree[i] == 0) que.push(i);
    }

    vector<int> topoOrder;
    topoOrder.reserve(numCourses);
    while (!que.empty()) {
        int course = que.front();
        que.pop();
        topoOrder.push_back(course);
        for (int neighbor : graph[course]) {
            degree[neighbor]--;
            if (degree[neighbor] == 0) {
                que.push(neighbor);
            }
        }
    }

    if (topoOrder.size() != numCourses) return {};
    return topoOrder;
}

#include "assert.hpp"

int main() {
    vector<vector<int>> prerequisites = {{1,0}};
    vector<int> expected = {0,1};
    ASSERT_EQ(findOrder(2, prerequisites), expected);

    prerequisites = {{1,0},{2,0},{3,1},{3,2}};
    vector<int> expected1 = {0,1,2,3};
    vector<int> expected2 = {0,2,1,3};
    vector<int> result = findOrder(4, prerequisites);
    ASSERT_TRUE(result == expected1 || result == expected2);

    prerequisites = {};
    expected = {0};
    ASSERT_EQ(findOrder(1, prerequisites), expected);
    
    prerequisites = {{0,1},{1,0}};
    expected = {};
    ASSERT_EQ(findOrder(2, prerequisites), expected);
}