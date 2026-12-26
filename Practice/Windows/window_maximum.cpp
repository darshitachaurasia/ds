// Return the maximum of every fixed-length window
// Discard expired indices at the front and dominated values at the back of the deque.
// O(n) time and O(k) auxiliary space. Invalid window sizes yield no results.
// Run: g++ -std=c++17 window_maximum.cpp -o check && ./check
#include <cassert>
#include <deque>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
VI maxima(const VI &a, int k) {
    if (k <= 0 || k > int(a.size()))
        return {};
    deque<int> q;
    VI result;
    for (int i = 0; i < int(a.size()); i++) {
        if (!q.empty() && q.front() <= i - k)
            q.pop_front();
        while (!q.empty() && a[q.back()] <= a[i])
            q.pop_back();
        q.push_back(i);
        if (i >= k - 1)
            result.push_back(a[q.front()]);
    }
    return result;
}
int main() {
    assert((maxima({1, 3, -1, -3, 5, 3, 6, 7}, 3) == VI{3, 3, 5, 5, 6, 7}));
    assert((maxima({4, 4, 2}, 2) == VI{4, 4}));
    assert((maxima({-3, -4}, 1) == VI{-3, -4}));
    assert((maxima({1}, 0).empty()));
    cout << "All checks passed\n";
}
