// Find the shortest eight-direction path through open cells
// Count visited cells including both endpoints. A one blocks entry and a zero is open.
// O(rows * cols) time and space for a rectangular grid. Diagonal corner cuts are allowed.
// Run: g++ -std=c++17 binary_maze.cpp -o check && ./check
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
int shortest(Grid a) {
    if (a.empty() || a[0].empty() || a[0][0] || a.back().back())
        return -1;
    int n = a.size(), m = a[0].size();
    queue<Point> q;
    q.emplace(0, 0);
    a[0][0] = 1;
    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();
        if (i == n - 1 && j == m - 1)
            return a[i][j];
        for (int r = max(0, i - 1); r <= min(n - 1, i + 1); r++)
            for (int c = max(0, j - 1); c <= min(m - 1, j + 1); c++)
                if (!a[r][c]) {
                    a[r][c] = a[i][j] + 1;
                    q.emplace(r, c);
                }
    }
    return -1;
}
int main() {
    assert((shortest({{0}}) == 1));
    assert((shortest({{0, 1}, {1, 0}}) == 2));
    assert((shortest({{0, 1, 0}, {0, 1, 0}}) == -1));
    assert((shortest({{0, 0, 0}, {1, 1, 0}}) == 3));
    assert((shortest({{1}}) == -1));
    cout << "All checks passed\n";
}
