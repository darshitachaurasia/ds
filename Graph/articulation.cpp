#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int timer;

void dfs(int node, int parent, vector<int> &vis, vector<int> &tin,
         vector<int> &low, vector<int> &mark,
         vector<vector<int>> &adj) {

    vis[node] = 1;
    tin[node] = low[node] = timer++;

    int children = 0;

    for (int child : adj[node]) {

        if (child == parent)
            continue;

        if (!vis[child]) {

            dfs(child, node, vis, tin, low, mark, adj);

            low[node] = min(low[node], low[child]);

            if (parent != -1 && low[child] >= tin[node])
                mark[node] = 1;

            children++;
        }
        else {
            low[node] = min(low[node], tin[child]);
        }
    }

    if (parent == -1 && children > 1)
        mark[node] = 1;
}

int findTunnelMaintenanceCost(int **arr, int n, int cost[]) {

    vector<vector<int>> adj(n);

    // Convert adjacency matrix to adjacency list
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i][j]) {
                adj[i].push_back(j);
                adj[j].push_back(i);
            }
        }
    }

    for (int i = 0; i < n; i++) {
        
       
        for (int j = 0; j < n; j++) {
            cout<< adj[i][j];
        }
    }
    vector<int> vis(n, 0);
    vector<int> tin(n, -1);
    vector<int> low(n, -1);
    vector<int> mark(n, 0);

    timer = 1;

    for (int i = 0; i < n; i++) {
        if (!vis[i])
            dfs(i, -1, vis, tin, low, mark, adj);
    }

    int ans = 0;

    for (int i = 0; i < n; i++) {
        if (mark[i])
            ans += cost[i];
    }

    return ans;
}

int main() {
    int n = 0;
    cin >> n;

    int **arr = new int *[n];

    for (int i = 0; i < n; i++) {
        arr[i] = new int[n];
        for (int j = 0; j < n; j++) {
            cin >> arr[i][j];
        }
    }

    int cost[n];

    for (int i = 0; i < n; i++)
        cin >> cost[i];

    cout << findTunnelMaintenanceCost(arr, n, cost);

    for (int i = 0; i < n; i++)
        delete[] arr[i];
        delete[] arr;

    return 0;
}