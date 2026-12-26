// Maximize minimum separation when placing k items
// Try the earliest legal positions greedily. Binary search the last feasible distance.
// O(n log n + n log(2 + span)) time and O(n) space for a copy. Each slot holds one item.
// Run: g++ -std=c++17 placement_distance.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long spacing(VI slots, int k) {
    if (k < 2 || k > int(slots.size()))
        return -1;
    sort(slots.begin(), slots.end());
    long long lo = 0, hi = 1LL * slots.back() - slots.front();
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        int used = 1, last = slots.front();
        for (size_t i = 1; i < slots.size(); i++)
            if (1LL * slots[i] - last >= mid) {
                last = slots[i];
                ++used;
            }
        if (used >= k)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}
int main() {
    assert((spacing({1, 2, 8, 4, 9}, 3) == 3));
    assert((spacing({1, 1, 1}, 2) == 0));
    assert((spacing({INT_MIN, INT_MAX}, 2) == 4294967295LL));
    assert((spacing({2}, 2) == -1));
    cout << "All checks passed\n";
}
