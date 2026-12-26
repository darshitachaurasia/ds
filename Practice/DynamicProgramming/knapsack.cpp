// Maximize value under a weight limit with each item available once
// Process capacity downward to ensure an item cannot feed its own transition.
// O(items * (capacity + 1)) time and O(capacity + 1) space for nonnegative (weight, value) pairs.
// Run: g++ -std=c++17 knapsack.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using Point = pair<int, int>;
long long bestValue(const vector<Point> &items, int capacity) {
    if (capacity < 0)
        return 0;
    vector<long long> dp(size_t(capacity) + 1);
    for (auto [weight, value] : items) {
        for (int room = capacity; room >= weight; --room)
            dp[room] = max(dp[room], dp[room - weight] + value);
    }
    return dp.back();
}
int main() {
    assert((bestValue({{2, 4}, {3, 5}, {4, 7}}, 5) == 9));
    assert((bestValue({{1, 2}}, 3) == 2));
    assert((bestValue({{0, 7}, {0, 3}}, 0) == 10));
    assert((bestValue({}, 5) == 0));
    cout << "All checks passed\n";
}
