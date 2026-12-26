// Find the nearest gate for every room
// Seed all gates (0) together. Walls (-1) block movement and INT_MAX marks unvisited
// rooms. O(rows * cols) time and queue space. Run: g++ -std=c++17 gate_distances.cpp -o
// check && ./check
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
Grid distances(Grid a) {
    queue<Point> q;
    for (int i = 0; i < int(a.size()); i++)
        for (int j = 0; j < int(a[i].size()); j++)
            if (a[i][j] == 0)
                q.emplace(i, j);
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        for (auto [di, dj] : directions) {
            int r = i + di, c = j + dj;
            if (inside(a, r, c) && a[r][c] == INT_MAX) {
                a[r][c] = a[i][j] + 1;
                q.emplace(r, c);
            }
        }
    }
    return a;
}
int main() {
    assert((distances({{0, INT_MAX, INT_MAX, 0}}) == Grid{{0, 1, 1, 0}}));
    assert((distances({{0, -1, INT_MAX}, {INT_MAX, -1, INT_MAX}}) ==
            Grid{{0, -1, INT_MAX}, {1, -1, INT_MAX}}));
    assert((distances({}).empty()));
    cout << "All checks passed\n";
}
