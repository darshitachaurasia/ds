// Count subarrays with exactly k distinct integers
// Subtract the count with at most k minus one distinct values from the count with at most k.
// O(n log(k + 1)) time and O(k) auxiliary space for positive k using ordered maps.
// Run: g++ -std=c++17 exactly_k_distinct.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <map>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
long long exactly(const VI &a, int k) {
    if (k <= 0)
        return 0;
    auto atMost = [&](int limit) {
        map<int, int> freq;
        long long total = 0;
        int left = 0;
        for (int right = 0; right < int(a.size()); right++) {
            ++freq[a[right]];
            while (int(freq.size()) > limit) {
                int x = a[left++];
                if (--freq[x] == 0)
                    freq.erase(x);
            }
            total += right - left + 1;
        }
        return total;
    };
    return atMost(k) - atMost(k - 1);
}
int main() {
    assert((exactly({1, 2, 1, 2, 3}, 2) == 7));
    assert((exactly({1, 1, 1}, 1) == 6));
    assert((exactly({-1, 0}, 3) == 0));
    assert((exactly({}, 0) == 0));
    assert((exactly(VI(100000, 7), 1) == 5000050000LL));
    cout << "All checks passed\n";
}
