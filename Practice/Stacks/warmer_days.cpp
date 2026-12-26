// Count the days until a strictly warmer reading
// Store unresolved days in decreasing temperature order. Equal readings must stay pending.
// O(n) time and space. Zero means no warmer day exists.
// Run: g++ -std=c++17 warmer_days.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
VI waits(const VI &t) {
    VI answer(t.size());
    stack<int> pending;
    for (int i = 0; i < int(t.size()); i++) {
        while (!pending.empty() && t[pending.top()] < t[i]) {
            int day = pending.top();
            pending.pop();
            answer[day] = i - day;
        }
        pending.push(i);
    }
    return answer;
}
int main() {
    assert((waits({73, 74, 75, 71, 69, 72, 76, 73}) == VI{1, 1, 4, 2, 1, 1, 0, 0}));
    assert((waits({3, 3, 4}) == VI{2, 1, 0}));
    assert((waits({3, 2, 1}) == VI{0, 0, 0}));
    assert((waits({}).empty()));
    cout << "All checks passed\n";
}
