#include <iostream>
#include <vector>
#include <climits>

using namespace std;

int ans = INT_MIN;

int dfs(int node, vector<vector<int>>& adj, vector<int>& values) {

    int bestChild = 0;

    for (int child : adj[node]) {
        bestChild = max(bestChild, dfs(child, adj, values));
    }

    int curr = values[node] + bestChild;

    ans = max(ans, curr);

    return curr;
}

int bestSumDownwardTreePath(vector<int> parent, vector<int> values) {

    int n = parent.size();

    vector<vector<int>> adj(n);

    for (int i = 1; i < n; i++)
        adj[parent[i]].push_back(i);

    dfs(0, adj, values);

    return ans;
}

int main() {

    vector<int> parent = {-1,0,1,2,0};
    vector<int> values = {5,7,-10,4,15};

    cout << bestSumDownwardTreePath(parent, values);

    return 0;
}