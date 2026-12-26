// Measure all exposed edges in a binary grid
// Each land square contributes four sides. Remove two for every shared side counted once.
// O(rows * cols) time and O(1) extra space. Lake shores count toward the result.
// Run: g++ -std=c++17 island_perimeter.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using Point = pair<int, int>;
using VI = vector<int>;
int perimeter(const Grid &a) {
    int total = 0;
    for (int i = 0; i < int(a.size()); i++)
        for (int j = 0; j < int(a[i].size()); j++) {
            if (!a[i][j])
                continue;
            total += 4;
            if (i && a[i - 1][j])
                total -= 2;
            if (j && a[i][j - 1])
                total -= 2;
        }
    return total;
}
int main() {
    assert((perimeter({{1, 1, 1}, {1, 0, 1}, {1, 1, 1}}) == 16));
    assert((perimeter({{1, 0}, {0, 1}}) == 8));
    assert((perimeter({{1, 1}}) == 6));
    assert((perimeter({}) == 0));
    cout << "All checks passed\n";
}
