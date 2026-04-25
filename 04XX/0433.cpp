#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

int minMutation(string startGene, string endGene, vector<string>& bank) {
    unordered_set<string> dict(bank.begin(), bank.end());
    if (!dict.contains(endGene)) return -1;

    queue<string> q;
    q.push(startGene);
    unordered_set<string> visited = {startGene};
    int step = 0;

    vector<char> choices = {'A','C','G','T'};

    while (!q.empty()) {
        int s = q.size();
        step++;
        while (s--) {
            string cur = q.front(); q.pop();
            for (int i = 0; i < cur.size(); i++) {
                char old = cur[i];
                for (char c : choices) {
                    if (c == old) continue;
                    cur[i] = c;
                    if (cur == endGene) return step;
                    if (dict.contains(cur) && !visited.contains(cur)) {
                        visited.insert(cur);
                        q.push(cur);
                    }
                }
                cur[i] = old; // restore
            }
        }
    }
    return -1;
}


#include "assert.hpp"

int main() {
    vector<string> bank;
    
    bank = {"AACCGGTA"};
    ASSERT_EQ(minMutation("AACCGGTT", "AACCGGTA", bank), 1);

    bank = {"AACCGGTA", "AACCGCTA", "AAACGGTA"};
    ASSERT_EQ(minMutation("AACCGGTT", "AAACGGTA", bank), 2);

    bank = {"AAAACCCC", "AAACCCCC", "AACCCCCC"};
    ASSERT_EQ(minMutation("AAAAACCC", "AACCCCCC", bank), 3);

    bank = {"AAAACCCA", "AAACCCAA", "AACCCAAA"};
    ASSERT_EQ(minMutation("AAAAACCC", "CCCCCCCC", bank), -1);
}