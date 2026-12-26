// Minimize ship capacity under a delivery deadline
// Greedily pack in order at each trial capacity. Larger capacities never require more days.
// O(n log(2 + sum)) time and O(1) space for nonnegative weights.
// Run: g++ -std=c++17 shipping_capacity.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long capacity(const VI &weights, int days) {
    if (days <= 0)
        return -1;
    long long lo = 0, hi = 0;
    for (int w : weights) {
        lo = max(lo, 1LL * w);
        hi += w;
    }
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2, load = 0;
        int used = 1;
        for (int w : weights) {
            if (load + w > mid) {
                ++used;
                load = 0;
            }
            load += w;
        }
        if (used <= days)
            hi = mid;
        else
            lo = mid + 1;
    }
    return lo;
}
int main() {
    assert((capacity({1, 2, 3, 1, 1}, 4) == 3));
    assert((capacity({3, 2, 2, 4, 1, 4}, 3) == 6));
    assert((capacity({INT_MAX, INT_MAX}, 1) == 4294967294LL));
    assert((capacity({}, 1) == 0));
    cout << "All checks passed\n";
}
