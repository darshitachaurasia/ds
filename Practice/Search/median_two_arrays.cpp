// Find the median of two sorted arrays without merging
// Partition the shorter array and infer the other cut. Cross-border values determine which way to move.
// O(log(min(m,n) + 2)) time and O(1) space. At least one array must be nonempty.
// Run: g++ -std=c++17 median_two_arrays.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
double median(const VI &a, const VI &b) {
    if (a.size() > b.size())
        return median(b, a);
    int m = a.size(), n = b.size(), lo = 0, hi = m;
    assert(n > 0);
    while (lo <= hi) {
        int i = lo + (hi - lo) / 2, j = (m + n + 1) / 2 - i;
        int al = i ? a[i - 1] : INT_MIN, ar = i < m ? a[i] : INT_MAX;
        int bl = j ? b[j - 1] : INT_MIN, br = j < n ? b[j] : INT_MAX;
        if (al > br)
            hi = i - 1;
        else if (bl > ar)
            lo = i + 1;
        else {
            if ((m + n) % 2)
                return max(al, bl);
            return (double(max(al, bl)) + min(ar, br)) / 2;
        }
    }
    return 0;
}
int main() {
    assert((median({1, 3}, {2}) == 2));
    assert((median({1, 2}, {3, 4}) == 2.5));
    assert((median({}, {INT_MIN, INT_MAX}) == -0.5));
    assert((median({INT_MAX}, {INT_MAX}) == INT_MAX));
    cout << "All checks passed\n";
}
