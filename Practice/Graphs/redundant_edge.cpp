// Find the first undirected edge that closes a cycle
// Compress paths and attach smaller trees to larger ones. Equal roots imply an existing path.
// O(V + E alpha(V)) amortized time and O(V) extra space. Vertices are numbered from zero.
// Run: g++ -std=c++17 redundant_edge.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;
using Point = pair<int, int>;
using VI = vector<int>;
Point redundant(int n, const vector<Point> &edges) {
    VI parent(n), size(n, 1);
    iota(parent.begin(), parent.end(), 0);
    auto root = [&](int v) {
        while (parent[v] != v) {
            parent[v] = parent[parent[v]];
            v = parent[v];
        }
        return v;
    };
    for (auto [u, v] : edges) {
        int a = root(u), b = root(v);
        if (a == b)
            return {u, v};
        if (size[a] < size[b])
            swap(a, b);
        parent[b] = a;
        size[a] += size[b];
    }
    return {-1, -1};
}
int main() {
    assert((redundant(3, {{0, 1}, {1, 2}, {2, 0}}) == Point{2, 0}));
    assert((redundant(2, {{0, 1}, {0, 1}}) == Point{0, 1}));
    assert((redundant(1, {{0, 0}}) == Point{0, 0}));
    assert((redundant(4, {{0, 1}, {2, 3}}) == Point{-1, -1}));
    cout << "All checks passed\n";
}
