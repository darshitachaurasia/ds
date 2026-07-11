#include <iostream>
#include<vector>
#include <algorithm>
using namespace std;
typedef long long int ll;
#define pb push_back 
int timer = 1;
void dfs(int node,int par,int tin[],int low[],int vis[],bool isBri[],vector<int>adj[]){
tin[node] = low[node] = timer++;
for(auto &u : adj[node]){
    if(u == par)continue;
    if(tin[u] == -1){
        dfs(u,node,tin,low,vis,isBri,adj);
        low[node] = min(low[node],low[u]);
        if(low[u] > tin[node] ){
            isBri[u] = true;
        }
    }
}
}
ll findTunnel(int **arr,int n,int cost[]){
    vector<int>adj[n];
    for(int i = 0; i < n; i++){
        int u = arr[i][0];
        int v = arr[i][1];
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    int tin[n+1] = {0};
    int low[n+1] = {0};
    int vis[n+1] = {0};
    bool isBri[n+1] = {false};
    dfs(0,-1,tin,low,vis,isBri,adj);
    ll s = 0;
    for(int i = 0 ; i < n ; i++){
        if(isBri[i]){
            s+=cost[i];
        }
    }
    return s;
}

int main(){
    int n = 0;
    cin>>n;
    int **arr;
    arr = new int*[n];
    for(int i = 0 ; i <n ; i++){
        arr[i] = new int[n];
        for(int j = 0 ; j < n ; j++){
            cin>>arr[i][j];
        }
    }
    int cost[n];
    for(int i = 0 ; i < n ; i++){
        cin>>cost[i];
    }
    cout<<findTunnel(arr,n,cost);
    return 0 ;
}