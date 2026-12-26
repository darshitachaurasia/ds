// Measure the longest strictly increasing subsequence
// Store the smallest possible tail for each length. Equal values replace a tail without extending it.
// O(n log(n + 1)) time and O(n) space.
// Run: g++ -std=c++17 increasing_subsequence.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int length(const VI &a) {
    VI tails;
    for (int x : a) {
        auto position = lower_bound(tails.begin(), tails.end(), x);
        if (position == tails.end())
            tails.push_back(x);
        else
            *position = x;
    }
    return tails.size();
}
int main() {
    assert((length({10, 9, 2, 5, 3, 7, 101, 18}) == 4));
    assert((length({2, 2, 2}) == 1));
    assert((length({}) == 0));
    assert((length({INT_MIN, 0, INT_MAX}) == 3));
    cout << "All checks passed\n";
}
