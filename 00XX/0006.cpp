#include <string>
#include <vector>
using namespace std;

string convert(string s, int numRows) {
	vector<string> temp(numRows);
	int n = s.size();
	string ans;
	int i = 0;

	while (i < n) {
		// Go downwards
		for (int j = 0; j < numRows && i < n; j++, i++) {
			temp[j] += s[i];
		}
		// Go upwards, excluding the first and last row
		for (int j = numRows - 2; j > 0 && i < n; j--, i++) {
			temp[j] += s[i];
		}
	}

	// Concatenate all rows
	for (int j = 0; j < numRows; j++) {
		ans += temp[j];
	}

	return ans;
}

#include "assert.hpp"

int main() {
    ASSERT_EQ(convert("PAYPALISHIRING", 3), "PAHNAPLSIIGYIR");
    ASSERT_EQ(convert("PAYPALISHIRING", 4), "PINALSIGYAHRPI");
    ASSERT_EQ(convert("A", 1), "A");
    return 0;
}