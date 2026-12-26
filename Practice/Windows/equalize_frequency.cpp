// Maximize the frequency attainable with unit increments
// After sorting, the cheapest elements to raise to a target are its nearest smaller neighbors.
// O(n log n) time and O(n) space for the input copy. The budget is nonnegative.
// Run: g++ -std=c++17 equalize_frequency.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int frequency(VI a, long long budget) {
    sort(a.begin(), a.end());
    long long sum = 0;
    int left = 0, best = 0;
    for (int i = 0; i < int(a.size()); i++) {
        sum += a[i];
        while (1LL * a[i] * (i - left + 1) - sum > budget)
            sum -= a[left++];
        best = max(best, i - left + 1);
    }
    return best;
}
int main() {
    assert((frequency({1, 2, 4}, 5) == 3));
    assert((frequency({1, 4, 8, 13}, 5) == 2));
    assert((frequency({-2, -2, 0}, 0) == 2));
    assert((frequency({}, 0) == 0));
    assert((frequency({INT_MIN, INT_MAX}, 4294967295LL) == 2));
    cout << "All checks passed\n";
}
