// Choose nonadjacent houses on a circular street
// Any valid selection excludes the first or last house. Solve both linear ranges and take the best.
// O(n) time and O(1) extra space. Skipping every house is allowed.
// Run: g++ -std=c++17 circular_houses.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long profit(const VI &a) {
    int n = a.size();
    if (!n)
        return 0;
    if (n == 1)
        return max(0, a[0]);
    auto linear = [&](int start, int end) {
        long long older = 0, previous = 0;
        for (int i = start; i < end; i++) {
            long long current = max(previous, older + a[i]);
            older = previous;
            previous = current;
        }
        return previous;
    };
    return max(linear(0, n - 1), linear(1, n));
}
int main() {
    assert((profit({2, 3, 2}) == 3));
    assert((profit({1, 2, 3, 1}) == 4));
    assert((profit({-1}) == 0));
    assert((profit({}) == 0));
    assert((profit({INT_MAX, 0, INT_MAX, 0}) == 4294967294LL));
    cout << "All checks passed\n";
}
