#include <vector>
#include <queue>
using namespace std;

bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    vector<vector<int>> graph(numCourses);
    vector<int> degree(numCourses);
    for (vector<int>& edge: prerequisites) {
        graph[edge[0]].push_back(edge[1]);
        degree[edge[1]]++;
    }

    queue<int> que;
    for (int i=0; i<graph.size(); i++) {
        if (degree[i]==0) que.push(i);
    }

    while (!que.empty()) {
        for (int vertex: graph[que.front()]) {
            degree[vertex]--;
            if (degree[vertex]==0) que.push(vertex);
        }
        que.pop();
    }

    bool hascycle =false;
	for (int i=0; i<degree.size(); i++) {
		if (degree[i]) return false;
	}

	return true;
}

#include "assert.hpp"

int main() {
    {
        int numCourses = 2;
        vector<vector<int>> prerequisites = {{1,0}};
        ASSERT_TRUE(canFinish(numCourses, prerequisites));
    }
    {
        int numCourses = 2;
        vector<vector<int>> prerequisites = {{1,0},{0,1}};
        ASSERT_FALSE(canFinish(numCourses, prerequisites));
    }
    return 0;
}