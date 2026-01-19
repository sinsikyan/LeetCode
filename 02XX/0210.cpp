#include <vector>
#include <queue>
using namespace std;

vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
    vector<vector<int>> graph(numCourses);
    vector<int> degree(numCourses);
    for (vector<int>& edge: prerequisites) {
        graph[edge[1]].push_back(edge[0]);
        degree[edge[0]]++;
    }

    queue<int> que;
    for (int i=0; i<graph.size(); i++) {
        if (degree[i]==0) que.push(i);
    }

    vector<int> topoOrder;
    topoOrder.reserve(numCourses);
    while (!que.empty()) {
        for (int vertex: graph[que.front()]) {
            degree[vertex]--;
            if (degree[vertex]==0) que.push(vertex);
        }
        topoOrder.push_back(que.front());
        que.pop();
    }

    if (topoOrder.size() != numCourses) return {};
    return topoOrder;
}

#include "assert.hpp"

int main() {
    {
        int numCourses = 2;
        vector<vector<int>> prerequisites = {{1,0}};
        vector<int> expected = {0,1};
        ASSERT_EQ(findOrder(numCourses, prerequisites), expected);
    }
    {
        int numCourses = 4;
        vector<vector<int>> prerequisites = {{1,0},{2,0},{3,1},{3,2}};
        vector<int> expected1 = {0,1,2,3};
        vector<int> expected2 = {0,2,1,3};
        vector<int> result = findOrder(numCourses, prerequisites);
        ASSERT_TRUE(result == expected1 || result == expected2);
    }
    {
        int numCourses = 1;
        vector<vector<int>> prerequisites = {};
        vector<int> expected = {0};
        ASSERT_EQ(findOrder(numCourses, prerequisites), expected);
    }
    {
        int numCourses = 2;
        vector<vector<int>> prerequisites = {{0,1},{1,0}};
        vector<int> expected = {};
        ASSERT_EQ(findOrder(numCourses, prerequisites), expected);
    }
    return 0;
}