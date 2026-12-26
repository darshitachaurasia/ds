// Locate the only unpaired value in a sorted array
// Before the singleton every pair starts at an even index. Align each midpoint to that parity.
// O(log n) time and O(1) space. All other values must occur exactly twice.
// Run: g++ -std=c++17 singleton_pairing.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int singleton(const VI &a) {
    assert(!a.empty());
    int lo = 0, hi = int(a.size()) - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        mid -= mid % 2;
        if (a[mid] == a[mid + 1])
            lo = mid + 2;
        else
            hi = mid;
    }
    return a[lo];
}
int main() {
    assert((singleton({1, 1, 2, 3, 3}) == 2));
    assert((singleton({-2, 0, 0}) == -2));
    assert((singleton({1, 1, 9}) == 9));
    assert((singleton({7}) == 7));
    cout << "All checks passed\n";
}
