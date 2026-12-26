// Identify vertices that cannot reach a directed cycle
// Start at terminals. Release a predecessor only after every outgoing edge leads to safety.
// O(V + E) time and space for zero-based adjacency lists.
// Run: g++ -std=c++17 safe_vertices.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using VI = vector<int>;
VI safe(const Grid &adj) {
    int n = adj.size();
    Grid parents(n);
    VI degree(n);
    queue<int> q;
    for (int i = 0; i < n; i++) {
        degree[i] = adj[i].size();
        if (!degree[i])
            q.push(i);
        for (int j : adj[i])
            parents[j].push_back(i);
    }
    while (!q.empty()) {
        int v = q.front();
        q.pop();
        for (int u : parents[v])
            if (--degree[u] == 0)
                q.push(u);
    }
    VI result;
    for (int i = 0; i < n; i++)
        if (!degree[i])
            result.push_back(i);
    return result;
}
int main() {
    assert((safe({{1, 2}, {2, 3}, {5}, {0}, {5}, {}, {}}) == VI{2, 4, 5, 6}));
    assert((safe({{0}, {}}) == VI{1}));
    assert((safe({{1}, {0}}).empty()));
    assert((safe({}).empty()));
    cout << "All checks passed\n";
}
