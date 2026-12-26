// Compute the minimum number of single-character edits
// Each state chooses insertion, deletion or substitution. Save the diagonal before overwriting it.
// O(mn + m + n) time and O(min(m,n) + 1) space for byte strings.
// Run: g++ -std=c++17 edit_distance.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int edits(const string &a, const string &b) {
    if (a.size() < b.size())
        return edits(b, a);
    VI dp(b.size() + 1);
    iota(dp.begin(), dp.end(), 0);
    for (int i = 1; i <= int(a.size()); i++) {
        int diagonal = dp[0];
        dp[0] = i;
        for (int j = 1; j <= int(b.size()); j++) {
            int old = dp[j];
            dp[j] = a[i - 1] == b[j - 1] ? diagonal : 1 + min({diagonal, dp[j - 1], old});
            diagonal = old;
        }
    }
    return dp.back();
}
int main() {
    assert((edits("kitten", "sitting") == 3));
    assert((edits("", "abc") == 3));
    assert((edits("aa", "aa") == 0));
    assert((edits("ab", "ba") == 2));
    cout << "All checks passed\n";
}
