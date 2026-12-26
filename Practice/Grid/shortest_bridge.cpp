// Connect two islands with the fewest water flips
// Flood one island first. Expand its whole perimeter in layers until touching the other
// island. O(rows * cols) time and space for a binary grid with two four-connected
// islands. Run: g++ -std=c++17 shortest_bridge.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using Point = pair<int, int>;
using VI = vector<int>;
const Point directions[] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
bool inside(const Grid &a, int r, int c) {
    return r >= 0 && r < int(a.size()) && c >= 0 && c < int(a[r].size());
}
int bridge(Grid a) {
    queue<Point> q;
    stack<Point> s;
    for (int i = 0; i < int(a.size()) && s.empty(); i++)
        for (int j = 0; j < int(a[i].size()); j++)
            if (a[i][j]) {
                s.emplace(i, j);
                a[i][j] = 2;
                break;
            }
    while (!s.empty()) {
        auto [i, j] = s.top();
        s.pop();
        q.emplace(i, j);
        for (auto [di, dj] : directions) {
            int r = i + di, c = j + dj;
            if (inside(a, r, c) && a[r][c] == 1) {
                a[r][c] = 2;
                s.emplace(r, c);
            }
        }
    }
    for (int flips = 0; !q.empty(); flips++) {
        for (auto left = q.size(); left; --left) {
            auto [i, j] = q.front();
            q.pop();
            for (auto [di, dj] : directions) {
                int r = i + di, c = j + dj;
                if (!inside(a, r, c) || a[r][c] == 2)
                    continue;
                if (a[r][c] == 1)
                    return flips;
                a[r][c] = 2;
                q.emplace(r, c);
            }
        }
    }
    return -1;
}
int main() {
    assert((bridge({{0, 1}, {1, 0}}) == 1));
    assert((bridge({{1, 0, 0, 0, 1}}) == 3));
    assert((bridge({{1, 1, 1, 0, 1}, {1, 0, 0, 0, 1}}) == 1));
    assert((bridge({}) == -1));
    cout << "All checks passed\n";
}
