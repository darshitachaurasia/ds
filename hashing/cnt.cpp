typedef long long int ll;
#include<iostream>
#include<vector>
using namespace std;
long long countStableSubarrays(vector<int>& a) {
    int n = a.size();
    vector<ll>p(n+1,0);
    for(int i = 0 ; i < n ; i++){
    p[i+1] = p[i]+a[i];
    }
    int l = 0;
    int r = 3;
    ll count = 0;
    while(l<r){
       ll k =  p[r-1]-p[l];
        if(k == a[r] && k == a[l-1]){
         count++;
        }
        l++;
        r++;
    }
    return count;
}
int main(){
    vector<int>a = {9,3,3,3,9};
    cout<<countStableSubarrays(a)<<endl;

}