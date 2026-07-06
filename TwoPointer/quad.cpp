#include <vector>
#include<iostream>
#include<algorithm>
using namespace std;

using ll = long long;

void solve() {
    int n;
    cin >> n;

    vector<ll> a(n);
    for (auto &x : a) cin >> x;

    ll k1, k2;
    cin >> k1 >> k2;

    sort(a.begin(), a.end());

    // s[i] = number of valid pairs (i,l)
    vector<ll> s(n, 0);

    for (int i = 0; i < n; i++) {
        auto it = upper_bound(a.begin() + i + 1, a.end(), k2 - a[i]);
        s[i] = a.end() - it;
    }

    // suffix sums
    vector<ll> suf(n + 1, 0);

    for (int i = n - 1; i >= 0; i--)
        suf[i] = suf[i + 1] + s[i];

    ll ans = 0;

    for (int j = 1; j <= n - 3; j++) {

        auto it = upper_bound(a.begin(), a.begin() + j, k1 - a[j]);

        ll left = (a.begin() + j) - it;

        ll right = suf[j + 1];

        ans += left * right;
    }

    cout << ans << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
}