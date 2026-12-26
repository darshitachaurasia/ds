// Check whether an undirected graph admits two colors
// Start a BFS in every uncolored component. A same-color edge witnesses a conflict.
// O(V + E) time and O(V) extra space on symmetric zero-based adjacency lists.
// Run: g++ -std=c++17 bipartite.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using VI = vector<int>;
bool bipartite(const Grid &adj) {
    VI color(adj.size(), -1);
    queue<int> q;
    for (int s = 0; s < int(adj.size()); s++) {
        if (color[s] != -1)
            continue;
        color[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : adj[u]) {
                if (color[v] == color[u])
                    return false;
                if (color[v] == -1) {
                    color[v] = 1 - color[u];
                    q.push(v);
                }
            }
        }
    }
    return true;
}
int main() {
    assert((bipartite({{1, 3}, {0, 2}, {1, 3}, {0, 2}})));
    assert((!bipartite({{}, {2, 3}, {1, 3}, {1, 2}})));
    assert((!bipartite({{0}})));
    assert((bipartite({})));
    cout << "All checks passed\n";
}
