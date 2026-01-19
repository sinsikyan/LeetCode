#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

int diff(string& a, string& b) {
    int d=0;
    for (int i=0; i<a.size(); i++) {
        if (a[i]!=b[i]) d++;
    }
    return d;
}

int minMutation(string startGene, string endGene, vector<string>& bank) {
    bank.push_back(startGene);
    unordered_map<string, vector<string>> mutations;
    for(int i=0; i<bank.size()-1; i++) {
        for (int j=i+1; j<bank.size(); j++) {
            if (diff(bank[i], bank[j])==1) {
                mutations[bank[i]].push_back(bank[j]);
                mutations[bank[j]].push_back(bank[i]);                
            }
        }
    }

    queue<string> q;
    q.push(startGene);
    unordered_set<string> visited = {startGene};
    int step =0;
    while(!q.empty()) {
        int s =q.size();
        step++;
        while (s--) {
            for (string str: mutations[q.front()]) {
                if (str==endGene) return step;
                if(!visited.contains(str)) {
                    q.push(str);
                    visited.insert(str);
                }
            }
            q.pop();
        }
    }
    return -1;
}

#include "assert.hpp"

int main() {
    {
        string startGene = "AACCGGTT";
        string endGene = "AACCGGTA";
        vector<string> bank = {"AACCGGTA"};
        ASSERT_EQ(minMutation(startGene, endGene, bank), 1);
    }
    {
        string startGene = "AACCGGTT";
        string endGene = "AAACGGTA";
        vector<string> bank = {"AACCGGTA", "AACCGCTA", "AAACGGTA"};
        ASSERT_EQ(minMutation(startGene, endGene, bank), 2);
    }
    {
        string startGene = "AAAAACCC";
        string endGene = "AACCCCCC";
        vector<string> bank = {"AAAACCCC", "AAACCCCC", "AACCCCCC"};
        ASSERT_EQ(minMutation(startGene, endGene, bank), 3);
    }
    {
        string startGene = "AAAAACCC";
        string endGene = "CCCCCCCC";
        vector<string> bank = {"AAAACCCA", "AAACCCAA", "AACCCAAA"};
        ASSERT_EQ(minMutation(startGene, endGene, bank), -1);
    }
    return 0;
}