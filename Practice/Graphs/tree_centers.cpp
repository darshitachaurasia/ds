// Find all minimum-height roots of an undirected tree
// Peel all current leaves together. The last one or two vertices are the centers.
// O(V) time and space. Input must be a connected simple tree with symmetric adjacency lists.
// Run: g++ -std=c++17 tree_centers.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using Grid = vector<vector<int>>;
using VI = vector<int>;
VI centers(const Grid &tree) {
    int left = tree.size();
    if (!left)
        return {};
    VI degree;
    queue<int> leaves;
    for (int i = 0; i < left; i++) {
        degree.push_back(tree[i].size());
        if (degree[i] <= 1)
            leaves.push(i);
    }
    while (left > 2) {
        int layer = leaves.size();
        if (!layer)
            return {};
        left -= layer;
        while (layer--) {
            int u = leaves.front();
            leaves.pop();
            for (int v : tree[u])
                if (--degree[v] == 1)
                    leaves.push(v);
        }
    }
    VI result;
    while (!leaves.empty()) {
        result.push_back(leaves.front());
        leaves.pop();
    }
    sort(result.begin(), result.end());
    return result;
}
int main() {
    assert((centers({{1}, {0, 2}, {1, 3}, {2}}) == VI{1, 2}));
    assert((centers({{1, 2, 3}, {0}, {0}, {0}}) == VI{0}));
    assert((centers({{}}) == VI{0}));
    assert((centers({}).empty()));
    cout << "All checks passed\n";
}
