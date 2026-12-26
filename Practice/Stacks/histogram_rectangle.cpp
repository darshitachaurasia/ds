// Find the largest rectangle under a histogram
// Keep increasing bar indices. A shorter bar fixes the right boundary for taller bars.
// O(n) time and space for nonnegative heights. A virtual zero flushes the stack.
// Run: g++ -std=c++17 histogram_rectangle.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long rectangle(const VI &height) {
    stack<int> indices;
    long long best = 0;
    int n = height.size();
    for (int i = 0; i <= n; i++) {
        int current = i == n ? 0 : height[i];
        while (!indices.empty() && height[indices.top()] >= current) {
            int h = height[indices.top()];
            indices.pop();
            int left = indices.empty() ? 0 : indices.top() + 1;
            best = max(best, 1LL * h * (i - left));
        }
        if (i < n)
            indices.push(i);
    }
    return best;
}
int main() {
    assert((rectangle({2, 1, 5, 6, 2, 3}) == 10));
    assert((rectangle({2, 2, 2}) == 6));
    assert((rectangle({}) == 0));
    assert((rectangle({INT_MAX, INT_MAX}) == 4294967294LL));
    assert((rectangle({1, 2, 3, 4}) == 6));
    cout << "All checks passed\n";
}
