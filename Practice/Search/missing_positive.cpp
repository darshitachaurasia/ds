// Find the kth missing positive integer
// The number missing through index i equals a[i] minus (i + 1). Search for its first crossing.
// O(log(n + 1)) time and O(1) space. Use strictly increasing positive values and positive k.
// Run: g++ -std=c++17 missing_positive.cpp -o check && ./check
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long missing(const VI &a, int k) {
    int lo = 0, hi = a.size();
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] - mid - 1 < k)
            lo = mid + 1;
        else
            hi = mid;
    }
    return 1LL * lo + k;
}
int main() {
    assert((missing({2, 3, 4, 7, 11}, 5) == 9));
    assert((missing({1, 2, 3}, 2) == 5));
    assert((missing({5, 6}, 1) == 1));
    assert((missing({}, 10) == 10));
    assert((missing({1}, INT_MAX) == 2147483648LL));
    cout << "All checks passed\n";
}
