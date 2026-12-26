// Minimize the number of coins for an exact amount
// Build amounts in increasing order so the same denomination can be reused.
// O(amount * (coins + 1)) time and O(amount + 1) space. Ignore nonpositive coins.
// Run: g++ -std=c++17 coin_change.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int fewest(const VI &coins, int amount) {
    if (amount < 0)
        return -1;
    VI dp(size_t(amount) + 1, INT_MAX);
    dp[0] = 0;
    for (int value = 1; value <= amount; value++)
        for (int c : coins)
            if (c > 0 && c <= value && dp[value - c] != INT_MAX)
                dp[value] = min(dp[value], dp[value - c] + 1);
    return dp.back() == INT_MAX ? -1 : dp.back();
}
int main() {
    assert((fewest({1, 3, 4}, 6) == 2));
    assert((fewest({2}, 3) == -1));
    assert((fewest({}, 0) == 0));
    assert((fewest({0, -1, 5}, 10) == 2));
    cout << "All checks passed\n";
}
