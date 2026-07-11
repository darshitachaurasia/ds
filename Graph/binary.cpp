#include <iostream>
#include <vector>
#define pb push_back

using namespace std;

int findroot(int n, vector<vector<int>> &adj) {
    for (int i = 0; i < n; i++) {
        if (adj[i].size() <= 2)
            return i;
    }
    return -1;
}

int main() {
    int V;
    cin >> V;

    vector<vector<int>> adj(V);

    for (int i = 0; i < V - 1; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;

        adj[u].pb(v);
        adj[v].pb(u);
    }

    int root = findroot(V, adj);

    if (root == -1)
        cout << "NO\n";
    else
        cout << "YES\nRoot = " << root + 1 << '\n';

    return 0;
}