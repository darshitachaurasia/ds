#include <iostream>
#include <vector>
typedef long long int ll;
using namespace std;

ll cost(vector<int> &r, vector<int> &c, vector<int> &s, int b) {
  ll l = 0;
  ll h = 1e18;
  int curr = 0;
  
  int n = r.size();
  ll ans = 0;
  
  while (l <= h) {
   ll m = l + (h - l) / 2;
   ll sum = 0;
    for (int i = 0; i < n; i++) {
        ll need = 1LL * r[i] * m;
        ll extra = max(0LL, need - (ll)s[i]);
        sum += extra * c[i];

        if (sum > b) break;
    }
    if (sum <= b) {
      ans = m;
      l = m + 1;
    } else {
      h = m - 1;
    }
  }
  return ans;
}

int main() {
  vector<int> r = {2,2,3,1};
  vector<int> s = {3,2,1,4};
  vector<int> c = {2,3,1,6};
  int b = 30;
  cout << cost(r, c, s, b) << endl;
}