// Find the shortest nonempty subarray reaching a target sum
// Keep increasing prefix sums in a deque. A later, smaller prefix dominates an earlier one.
// O(n) time and space. Values and the target may be negative.
// Run: g++ -std=c++17 shortest_target.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int shortest(const VI &a, long long target) {
    int n = a.size(), best = INT_MAX;
    vector<long long> prefix(n + 1);
    deque<int> q;
    for (int i = 0; i <= n; i++) {
        if (i)
            prefix[i] = prefix[i - 1] + a[i - 1];
        while (!q.empty() && prefix[i] - prefix[q.front()] >= target) {
            best = min(best, i - q.front());
            q.pop_front();
        }
        while (!q.empty() && prefix[i] <= prefix[q.back()])
            q.pop_back();
        q.push_back(i);
    }
    return best == INT_MAX ? -1 : best;
}
int main() {
    assert((shortest({2, -1, 2}, 3) == 3));
    assert((shortest({84, -37, 32, 40, 95}, 167) == 3));
    assert((shortest({}, 0) == -1));
    assert((shortest({-2, -1}, -1) == 1));
    assert((shortest({1}, 2) == -1));
    cout << "All checks passed\n";
}
