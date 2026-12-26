// Select the kth smallest entry in a row- and column-sorted matrix
// Count entries at most the midpoint from the bottom left. Each move removes a row or column.
// O((rows + cols) log(2 + value range)) time and O(1) space. Require a valid one-based rank.
// Run: g++ -std=c++17 sorted_matrix_rank.cpp -o check && ./check
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
int kth(const Grid &a, long long k) {
    long long lo = a[0][0], hi = a.back().back();
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2, total = 0;
        int r = int(a.size()) - 1, c = 0;
        while (r >= 0 && c < int(a[0].size())) {
            if (a[r][c] <= mid) {
                total += r + 1;
                ++c;
            } else
                --r;
        }
        if (total >= k)
            hi = mid;
        else
            lo = mid + 1;
    }
    return int(lo);
}
int main() {
    assert((kth({{1, 5, 9}, {10, 11, 13}, {12, 13, 15}}, 8) == 13));
    assert((kth({{-4, -4, 2}, {0, 2, 3}}, 2) == -4));
    assert((kth({{INT_MIN, INT_MAX}}, 2) == INT_MAX));
    assert((kth({{7}}, 1) == 7));
    cout << "All checks passed\n";
}
