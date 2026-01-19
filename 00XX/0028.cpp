#include <string>
#include <vector>
using namespace std;

vector<int> LSP(string key){
	int m = key.size();
	vector<int> lsp(m,0);
	int j = 0;

	for (int i = 1; i < m; i++) {
		while (j > 0 && key[i] != key[j]) {
			j = lsp[j-1];
		}
		if (key[i] == key[j]) {
			j++;
		}
		lsp[i] = j;
	}

	return lsp;
}

int strStr(string haystack, string needle) {
	int n = haystack.size();
	int m = needle.size();
	std::vector<int> lsp = LSP(needle);
	int j = 0;

	for (int i = 0; i < n; i++) {
		while (j > 0 && haystack[i] != needle[j]) {
			j = lsp[j-1];
		}
		if (haystack[i] == needle[j]) {
			if (j == m - 1) {
				return i - m + 1;
			} else {
				j++;
			}
		}
	}

	return -1;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(strStr("hello", "ll"), 2);
    ASSERT_EQ(strStr("aaaaa", "bba"), -1);
    ASSERT_EQ(strStr("a", "a"), 0);
    ASSERT_EQ(strStr("mississippi", "issip"), 4);
    return 0;
}