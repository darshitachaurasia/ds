#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
#include <numeric>

using namespace std;

// Structure to represent an edge
struct Edge {
    int w, u, v, id;
    bool operator<(const Edge& other) const {
        return w < other.w;
    }
};

// Global variables for Bridge Detection
int timer_val;
vector<vector<pair<int, int>>> adj; // stores {neighbor, edge_id}
vector<int> tin, low;
vector<bool> is_bridge_edge;

void dfs(int u, int p_edge_idx) {
    tin[u] = low[u] = timer_val++;
    for (auto& edge : adj[u]) {
        int v = edge.first;
        int current_edge_idx = edge.second;

        if (current_edge_idx == p_edge_idx) continue;

        if (tin[v] != -1) {
            // Back-edge
            low[u] = min(low[u], tin[v]);
        } else {
            // Tree-edge
            dfs(v, current_edge_idx);
            low[u] = min(low[u], low[v]);
            if (low[v] > tin[u]) {
                is_bridge_edge[current_edge_idx] = true;
            }
        }
    }
}

// DSU Structure for Kruskal's Algorithm
struct DSU {
    vector<int> parent, rank;
    DSU(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);
        rank.assign(n, 0);
    }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]); // Path compression
    }
    bool unite(int i, int j) {
        int root_i = find(i);
        int root_j = find(j);
        if (root_i != root_j) {
            if (rank[root_i] < rank[root_j]) {
                parent[root_i] = root_j;
            } else if (rank[root_i] > rank[root_j]) {
                parent[root_j] = root_i;
            } else {
                parent[root_j] = root_i;
                rank[root_i]++;
            }
            return true;
        }
        return false;
    }
};

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int N, K;
    if (!(cin >> N >> K)) return 0;

    vector<Edge> edges(K);
    adj.resize(N);
    
    // Map to keep track of multi-edges between the same pair of nodes
    map<pair<int, int>, vector<int>> edge_tracker;

    for (int i = 0; i < K; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        edges[i].id = i;
        
        int u = edges[i].u;
        int v = edges[i].v;
        if (u > v) swap(u, v);
        edge_tracker[{u, v}].push_back(i);
   
        adj[edges[i].u].push_back({edges[i].v, i});
        adj[edges[i].v].push_back({edges[i].u, i});
    }

    // Initialize Tarjan's bridge variables
    timer_val = 0;
   tin.assign(N, -1);
    low.assign(N, -1);
    is_bridge_edge.assign(K, false);

    for (int i = 0; i < N; ++i) {
        if (tin[i] == -1) {
            dfs(i, -1);
        }
    }

    // Multi-edges between two same nodes cannot be a bridge
    for (auto& pair : edge_tracker) {
        if (pair.second.size() > 1) {
            for (int id : pair.second) {
                is_bridge_edge[id] = false;
            }
        }
    }

    // Identify "corner" places
    vector<bool> is_corner(N, true);
    vector<bool> has_connections(N, false);

    for (int i = 0; i < K; ++i) {
        has_connections[edges[i].u] = true;
        has_connections[edges[i].v] = true;
        if (!is_bridge_edge[i]) {
            is_corner[edges[i].u] = false;
            is_corner[edges[i].v] = false;
        }
    }

    int remaining_count = 0;
    for (int i = 0; i < N; ++i) {
        if (!has_connections[i]) {
            is_corner[i] = true;
        }
        if (!is_corner[i]) {
            remaining_count++;
        }
    }

    // If 1 or 0 nodes remain, cost to link them is 0
    if (remaining_count <= 1) {
        cout << 0 << "\n";
        return 0;
    }

    // Kruskal's MST Algorithm
    sort(edges.begin(), edges.end());
    DSU dsu(N);
    long long mst_cost = 0;

    for (int i = 0; i < K; ++i) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        if (!is_corner[u] && !is_corner[v]) {
            if (dsu.unite(u, v)) {
                mst_cost += w;
            }
        }
    }

    cout << mst_cost << "\n";

    return 0;
}