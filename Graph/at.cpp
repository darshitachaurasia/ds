#include <iostream>
#include <vector>
#include <algorithm>

#include <set>
using namespace std;

int timer = 1;

void dfs(int node, int parent, vector<int> &vis, vector<int> &tin,
         vector<int> &low, vector<int> &mark, vector<int> adj[]) {

    vis[node] = 1;
    tin[node] = low[node] = timer++;

    int child = 0;

    for (int it : adj[node]) {

        if (it == parent) continue;

        if (!vis[it]) {

            dfs(it, node, vis, tin, low, mark, adj);

            low[node] = min(low[node], low[it]);

            if (low[it] >= tin[node] && parent != -1)
                mark[node] = 1;

            child++;
        }
        else {
            low[node] = min(low[node], tin[it]);
        }
    }

    if (parent == -1 && child > 1)
        mark[node] = 1;
}

vector<int> articulationPoints(int n, vector<int> adj[]) {

    vector<int> vis(n, 0), tin(n), low(n), mark(n, 0);

    for (int i = 0; i < n; i++)
        if (!vis[i])
            dfs(i, -1, vis, tin, low, mark, adj);

    vector<int> ans;
    set<int> b;
    for (int i = 0; i < n; i++){
        if (mark[i]){
            ans.push_back(i);
            for(int child : adj[i]){
                b.insert( child);}
            }
        
}
    if (ans.empty())
        return {-1};

    for (int x : b)
        cout << x << " ";

}

int main() {

    int n = 16;

    int mat[16][16] = {
        {0,1,1,0,1,1,0,0,0,0,0,0,0,0,0,0},
        {1,0,0,1,0,0,0,0,0,0,1,1,0,0,0,0},
        {1,0,0,1,0,0,1,1,0,0,0,0,0,0,0,0},
        {0,1,1,0,0,0,0,0,1,1,0,0,0,0,0,0},
        {1,0,0,0,0,1,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,1,0,0,0,0,0,0,0,0,0,0,1},
        {0,0,1,0,0,0,0,1,0,0,0,0,1,0,0,0},
        {0,0,1,0,0,0,1,0,0,0,0,0,1,0,0,0},
        {0,0,0,1,0,0,0,0,0,1,0,0,0,1,0,0},
        {0,0,0,1,0,0,0,0,1,0,0,0,0,1,0,0},
        {0,1,0,0,0,0,0,0,0,0,0,1,0,0,1,0},
        {0,1,0,0,0,0,0,0,0,0,1,0,0,0,1,0},
        {0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0,0,0,1,1,0,0,0,0},
        {0,0,0,0,1,1,0,0,0,0,0,0,0,0,0,0}
    };

    vector<int> adj[16];

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (mat[i][j])
                adj[i].push_back(j);
        }
    }

  articulationPoints(n, adj);

    cout << "Articulation Points:\n";
  
    cout << endl;

    return 0;
}