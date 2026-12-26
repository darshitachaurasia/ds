// Maximize trading profit with a one-day cooldown after each sale
// Keep separate states for holding, selling today and resting. Only yesterday's rest allows a buy.
// O(n) time and O(1) space for nonnegative daily prices.
// Run: g++ -std=c++17 stock_cooldown.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long trade(const VI &prices) {
    long long hold = LLONG_MIN / 2, sold = 0, rest = 0;
    for (int p : prices) {
        long long nextHold = max(hold, rest - p);
        long long nextSold = hold + p;
        rest = max(rest, sold);
        hold = nextHold;
        sold = nextSold;
    }
    return max(rest, sold);
}
int main() {
    assert((trade({1, 2, 3, 0, 2}) == 3));
    assert((trade({5, 4, 3}) == 0));
    assert((trade({}) == 0));
    assert((trade({0, INT_MAX, 0, 0, INT_MAX}) == 4294967294LL));
    cout << "All checks passed\n";
}
