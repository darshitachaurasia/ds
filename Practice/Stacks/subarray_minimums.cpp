// Sum the minimum values of all contiguous subarrays
// Pop on equality so the rightmost minimum owns each tied subarray. Multiply its left and right choices.
// O(n) time and space. Return the sum modulo 1000000007, including for negative inputs.
// Run: g++ -std=c++17 subarray_minimums.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int sumMin(const VI &a) {
    constexpr long long mod = 1000000007;
    long long answer = 0;
    stack<int> active;
    int n = a.size();
    for (int i = 0; i <= n; i++) {
        while (!active.empty() && (i == n || a[active.top()] >= a[i])) {
            int mid = active.top();
            active.pop();
            int left = active.empty() ? -1 : active.top();
            long long ways = 1LL * (mid - left) * (i - mid) % mod;
            answer = (answer + ways * a[mid]) % mod;
        }
        if (i < n)
            active.push(i);
    }
    return int((answer + mod) % mod);
}
int main() {
    assert((sumMin({3, 1, 2, 4}) == 17));
    assert((sumMin({2, 2, 2}) == 12));
    assert((sumMin({-1, 2}) == 0));
    assert((sumMin({-1}) == 1000000006));
    assert((sumMin({}) == 0));
    cout << "All checks passed\n";
}
