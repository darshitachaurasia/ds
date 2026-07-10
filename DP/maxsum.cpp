/**#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long int ll ;

int main(){
   
     ll n = 5;

    
     vector<int>arr = {-1,2,4,9,0};
     vector<int>dp(n+1);
     dp[0] = arr[0];
     dp[1] = max(arr[0],arr[1]);
     
     for(int i = 2 ; i < n;i++){
       dp[i] = max(dp[i-1],dp[i-2]+arr[i]);
      cout<<"d"<<dp[i]<<endl;  
     }
     cout<<dp[n-1]<<endl;

}**/
/**#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long int ll ;

int dp[1005][105];
int main(){
   
     ll n = 5;
     ll k = 2;
    
     vector<int>arr = {-1,2,4,9,0};
    for(int i = 0 ; i < n ; i++ ){
     dp[i][0] = 0;
    }
     dp[0][1] = arr[0];
     dp[1][1] = max(arr[0],arr[1]);
     
     for(int i = 2 ; i < n;i++){
      for(int j = 1 ; j <= k ; j++){
       dp[i][j] = max(dp[i-1][j],dp[i-2][j-1]+arr[i]);
      cout<<"d"<<dp[i][j]<<endl;  
      if(j != k) cout<<"not enough yet";
      if(j == k) cout<<"finally";
     }
    }
     cout<<dp[n-1][k]<<endl;

}**/

#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;
typedef long long int ll ;

ll dp[1005][105];int main(){
   
    ll n = 5;
    ll k = 2;
   ll P = 3;
    vector<int>arr = {-1,2,4,9,0};
   for(int i = 0 ; i < n ; i++ ){
    dp[i][0] = 0;
   }
    dp[0][1] = arr[0];
    dp[1][1] = max(arr[0],arr[1]);
    
    for(int i = 2 ; i < n;i++){
     for(int j = 1 ; j <= k ; j++){
      dp[i][j] = max(dp[i-1][j], max(dp[i-2][j-1]+arr[i], arr[i]+arr[i -1]+dp[i-2][j-2] - P));
     cout<<"d"<<dp[i][j]<<endl;  
     if(j != k) cout<<"not enough yet";
     if(j == k) cout<<"finally";
    }
   }
    cout<<dp[n-1][k]<<endl;

}

