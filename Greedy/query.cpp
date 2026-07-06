#include <iostream>
#include <vector>

typedef long long int ll;
using namespace std;
vector<ll> query(vector<int> &p, vector<int> &q) {

  int n = p.size();
 
  vector<ll> ans(q.size());

  int j = 0;
  while (j < q.size()) {
    ll sum = 0;
    for (int i = 0; i < n; i++) {
      sum += abs(p[i] - (ll)q[j]);
    }
    ans[j] = sum;
    j++;
  
  }
 
 
    return ans;
}
int main() {
  vector<int> p = {2,5,1};
  vector<int> q = {8,4,3};
  vector<ll> ans = query(p, q);

for (ll x : ans) {
    cout << x << " ";
}
cout << endl;
}