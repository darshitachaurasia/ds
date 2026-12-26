// Find the area of the largest all-one square
// Track the side ending at each cell. Save the previous diagonal before overwriting a
// row. O(rows * cols) time and O(cols) space for a rectangular binary grid. Run: g++
// -std=c++17 largest_square.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using Point = pair<int, int>;
using VI = vector<int>;
long long area(const Grid &a) {
    if (a.empty())
        return 0;
    VI dp(a[0].size() + 1);
    int best = 0;
    for (const auto &row : a) {
        int diagonal = 0;
        for (size_t j = 1; j < dp.size(); j++) {
            int above = dp[j];
            dp[j] = row[j - 1] ? 1 + min({above, dp[j - 1], diagonal}) : 0;
            diagonal = above;
            best = max(best, dp[j]);
        }
    }
    return 1LL * best * best;
}
int main() {
    assert((area({{1, 1, 1}, {1, 1, 1}}) == 4));
    assert((area({{0, 1}, {1, 1}}) == 1));
    assert((area({{0, 0}}) == 0));
    assert((area({}) == 0));
    cout << "All checks passed\n";
}
