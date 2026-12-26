// Count land cells trapped away from the boundary
// Erase all four-connected land reachable from any edge, then sum the remaining ones.
// O(rows * cols) time and space on a rectangular binary grid.
// Run: g++ -std=c++17 enclaves.cpp -o check && ./check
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
int trapped(Grid a) {
    queue<Point> q;
    int n = a.size();
    if (!n)
        return 0;
    int m = a[0].size();
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (a[i][j] && (i == 0 || i == n - 1 || j == 0 || j == m - 1)) {
                q.emplace(i, j);
                a[i][j] = 0;
            }
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        for (auto [di, dj] : directions) {
            int r = i + di, c = j + dj;
            if (inside(a, r, c) && a[r][c]) {
                a[r][c] = 0;
                q.emplace(r, c);
            }
        }
    }
    int total = 0;
    for (auto &row : a)
        total += count(row.begin(), row.end(), 1);
    return total;
}
int main() {
    assert((trapped({{1, 0, 0, 0}, {0, 1, 1, 0}, {0, 0, 0, 0}}) == 2));
    assert((trapped({{0, 1, 0}, {0, 1, 0}, {0, 0, 0}}) == 0));
    assert((trapped({{1, 1}}) == 0));
    assert((trapped({}) == 0));
    cout << "All checks passed\n";
}
