#include<iostream>
#include<vector>
using namespace std;
#define ll long long;

int main(){
   
     ll n;

     cin>>n;
     vector<int>arr;
     vector<int>dp(n+1);
     for(int i = 0 ; i < n;i++){
       dp[i] = max(dp[i-1],dp[i-2]);
        
     }
     return dp[n];

}