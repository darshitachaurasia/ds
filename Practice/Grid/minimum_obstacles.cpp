// Minimize obstacle removals with zero-one BFS
// Entering a zero costs nothing, so push it to the front. Entering a one costs one.
// O(rows * cols) time and space. The initial square is free in this binary grid.
// Run: g++ -std=c++17 minimum_obstacles.cpp -o check && ./check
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
int removals(const Grid &a) {
    if (a.empty() || a[0].empty())
        return -1;
    Grid dist(a.size(), VI(a[0].size(), INT_MAX));
    deque<Point> q{{0, 0}};
    dist[0][0] = 0;
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop_front();
        for (auto [di, dj] : directions) {
            int r = i + di, c = j + dj;
            if (!inside(a, r, c))
                continue;
            int cost = dist[i][j] + a[r][c];
            if (cost >= dist[r][c])
                continue;
            dist[r][c] = cost;
            if (a[r][c])
                q.emplace_back(r, c);
            else
                q.emplace_front(r, c);
        }
    }
    return dist.back().back();
}
int main() {
    assert((removals({{0, 1, 1}, {0, 0, 0}}) == 0));
    assert((removals({{0, 1, 1, 0}}) == 2));
    assert((removals({{0, 1}, {1, 0}}) == 1));
    assert((removals({{0}}) == 0));
    cout << "All checks passed\n";
}
