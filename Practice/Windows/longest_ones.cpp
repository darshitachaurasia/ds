// Maximize consecutive ones after flipping at most k zeros
// When the zero budget is exceeded, advance the left edge until the window is feasible again.
// O(n) time and O(1) extra space for a binary array.
// Run: g++ -std=c++17 longest_ones.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int longest(const VI &a, int k) {
    if (k < 0)
        return 0;
    int best = 0, left = 0, zeros = 0;
    for (int right = 0; right < int(a.size()); right++) {
        zeros += a[right] == 0;
        while (zeros > k)
            zeros -= a[left++] == 0;
        best = max(best, right - left + 1);
    }
    return best;
}
int main() {
    assert((longest({1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0}, 2) == 6));
    assert((longest({0, 0}, 0) == 0));
    assert((longest({1, 0, 1}, 4) == 3));
    assert((longest({}, 2) == 0));
    cout << "All checks passed\n";
}
