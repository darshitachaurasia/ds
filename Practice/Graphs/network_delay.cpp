// Compute the time for a signal to reach every vertex
// Dijkstra skips stale heap entries. The last arrival determines the delay if all nodes are reachable.
// O((V + E) log(E + 2)) time and O(V + E) space. Use nonnegative (neighbor, weight) pairs.
// Run: g++ -std=c++17 network_delay.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <climits>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;
using Point = pair<int, int>;
long long delay(const vector<vector<Point>> &adj, int start) {
    using Entry = pair<long long, int>;
    priority_queue<Entry, vector<Entry>, greater<Entry>> q;
    vector<long long> d(adj.size(), LLONG_MAX);
    q.emplace(0, start);
    d[start] = 0;
    while (!q.empty()) {
        auto [cost, u] = q.top();
        q.pop();
        if (cost != d[u])
            continue;
        for (auto [v, w] : adj[u])
            if (cost + w < d[v]) {
                d[v] = cost + w;
                q.emplace(d[v], v);
            }
    }
    long long last = 0;
    for (auto t : d) {
        if (t == LLONG_MAX)
            return -1;
        last = max(last, t);
    }
    return last;
}
int main() {
    assert((delay({{{1, 9}, {2, 1}}, {}, {{1, 2}}}, 0) == 3));
    assert((delay({{}, {}}, 0) == -1));
    assert((delay({{}}, 0) == 0));
    assert((delay({{{1, INT_MAX}}, {{2, 2}}, {}}, 0) == 2147483649LL));
    cout << "All checks passed\n";
}
