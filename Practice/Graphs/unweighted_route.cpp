// Reconstruct a shortest route in an unweighted graph
// Record each parent at first discovery. Reverse the destination's parent chain to recover the path.
// O(V + E) time and O(V) extra space. Both endpoints must be valid vertex indices.
// Run: g++ -std=c++17 unweighted_route.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using VI = vector<int>;
VI route(const Grid &adj, int start, int goal) {
    VI parent(adj.size(), -1);
    queue<int> q;
    q.push(start);
    parent[start] = start;
    while (!q.empty() && parent[goal] < 0) {
        int u = q.front();
        q.pop();
        for (int v : adj[u])
            if (parent[v] < 0) {
                parent[v] = u;
                q.push(v);
            }
    }
    if (parent[goal] < 0)
        return {};
    VI path;
    for (int v = goal; v != start; v = parent[v])
        path.push_back(v);
    path.push_back(start);
    reverse(path.begin(), path.end());
    return path;
}
int main() {
    assert((route({{1, 2}, {3}, {4}, {4}, {}}, 0, 4) == VI{0, 2, 4}));
    assert((route({{1}, {0}, {}}, 0, 2).empty()));
    assert((route({{}}, 0, 0) == VI{0}));
    assert((route({{1}, {}}, 1, 0).empty()));
    cout << "All checks passed\n";
}
