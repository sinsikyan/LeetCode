#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>
using namespace std;

double dfs(unordered_map<string, unordered_map<string, double>>& graph,
    unordered_set<string>& visited, string a, string& b) {

    if (a == b) return 1;
    visited.insert(a);
    for (const auto& [neighbor, value]: graph[a]) {
        if (visited.contains(neighbor)) continue;
        double result = dfs(graph, visited, neighbor, b);
        if (result > 0) return value * result;
    }
    return -1;
}


vector<double> calcEquation(vector<vector<string>>& equations,
    vector<double>& values, vector<vector<string>>& queries) {
        
    unordered_map<string, unordered_map<string, double>> graph;
    for (int i=0; i<equations.size(); i++) {
        graph[equations[i][0]][equations[i][1]] = values[i];
        graph[equations[i][1]][equations[i][0]] = 1.0/values[i];
    }

    vector<double> result;
    for (vector<string>& q:queries) {
        if (!graph.contains(q[0]) or !graph.contains(q[1])) {
            result.push_back(-1);
        }else {
            unordered_set<string> visited;
            result.push_back(dfs(graph, visited, q[0], q[1]));
        }
    }
    return result;
}

#include "assert.hpp"

int main() {
    {
        vector<vector<string>> equations = {{"a","b"},{"b","c"}};
        vector<double> values = {2.0,3.0};
        vector<vector<string>> queries = {{"a","c"},{"b","a"},{"a","e"},
            {"a","a"},{"x","x"}};
        vector<double> expected = {6.0,0.5,-1.0,1.0,-1.0};
        vector<double> result = calcEquation(equations, values, queries);
        ASSERT_TRUE(result == expected);
    }
    {
        vector<vector<string>> equations = {{"x1","x2"},{"x2","x3"},
            {"x3","x4"},{"x4","x5"}};
        vector<double> values = {3.0,4.0,5.0,6.0};
        vector<vector<string>> queries = {{"x1","x5"},{"x5","x2"},
            {"x2","x4"},{"x2","x2"},{"x2","x9"},{"x9","x9"}};
        vector<double> expected = {360.0,0.008333333333333333,
            20.0,1.0,-1.0,-1.0};
        vector<double> result = calcEquation(equations, values, queries);
        ASSERT_TRUE(result == expected);
    }
    return 0;
}