// Compute the floor square root without floating point
// Compare mid to x divided by mid to avoid overflowing the square. Start probes at one.
// O(log(x + 2)) time and O(1) space. Return -1 for negative inputs.
// Run: g++ -std=c++17 integer_root.cpp -o check && ./check
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
long long root(long long x) {
    if (x < 0)
        return -1;
    long long lo = 1, hi = x;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (mid <= x / mid)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return hi;
}
int main() {
    assert((root(0) == 0));
    assert((root(16) == 4));
    assert((root(15) == 3));
    assert((root(LLONG_MAX) == 3037000499LL));
    assert((root(-1) == -1));
    cout << "All checks passed\n";
}
