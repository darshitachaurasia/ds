// Compute trapped rainwater by closing basins
// When a higher bar appears, pop the basin floor and fill up to the shorter wall.
// O(n) time and space. Heights are nonnegative and bars have unit width.
// Run: g++ -std=c++17 rainwater.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long water(const VI &h) {
    stack<int> walls;
    long long volume = 0;
    for (int i = 0; i < int(h.size()); i++) {
        while (!walls.empty() && h[i] > h[walls.top()]) {
            int bottom = walls.top();
            walls.pop();
            if (walls.empty())
                break;
            int left = walls.top();
            int depth = min(h[i], h[left]) - h[bottom];
            volume += 1LL * depth * (i - left - 1);
        }
        walls.push(i);
    }
    return volume;
}
int main() {
    assert((water({0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}) == 6));
    assert((water({4, 2, 0, 3, 2, 5}) == 9));
    assert((water({1, 2, 3}) == 0));
    assert((water({}) == 0));
    assert((water({INT_MAX, 0, 0, INT_MAX}) == 4294967294LL));
    cout << "All checks passed\n";
}
