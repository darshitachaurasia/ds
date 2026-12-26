// Find the lexicographically first valid course schedule
// Each pair is (course, prerequisite). Choose the smallest ready course with a min heap.
// O(E + V log V) time and O(V + E) space. Empty output indicates a cycle or no courses.
// Run: g++ -std=c++17 course_order.cpp -o check && ./check
#include <cassert>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using Point = pair<int, int>;
using VI = vector<int>;
VI schedule(int n, const vector<Point> &pairs) {
    Grid adj(n);
    VI degree(n), order;
    for (auto [v, u] : pairs) {
        adj[u].push_back(v);
        ++degree[v];
    }
    priority_queue<int, VI, greater<int>> ready;
    for (int i = 0; i < n; i++)
        if (!degree[i])
            ready.push(i);
    while (!ready.empty()) {
        int u = ready.top();
        ready.pop();
        order.push_back(u);
        for (int v : adj[u])
            if (--degree[v] == 0)
                ready.push(v);
    }
    if (int(order.size()) != n)
        return {};
    return order;
}
int main() {
    assert((schedule(4, {{1, 0}, {2, 0}, {3, 2}, {3, 1}}) == VI{0, 1, 2, 3}));
    assert((schedule(2, {{0, 1}, {1, 0}}).empty()));
    assert((schedule(3, {{0, 1}}) == VI{1, 0, 2}));
    assert((schedule(1, {{0, 0}}).empty()));
    cout << "All checks passed\n";
}
