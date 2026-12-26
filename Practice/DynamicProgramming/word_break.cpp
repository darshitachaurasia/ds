// Decide whether a string can be segmented into dictionary words
// Reachable prefix lengths seed the next match. Compare in place to avoid substring allocations.
// O(n * (1 + dictionary bytes + word count)) time and O(n) space.
// Run: g++ -std=c++17 word_break.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
bool segment(const string &s, const vector<string> &words) {
    vector<bool> reachable(s.size() + 1);
    reachable[0] = true;
    for (size_t i = 0; i < s.size(); i++) {
        if (!reachable[i])
            continue;
        for (const auto &w : words)
            if (!w.empty() && s.compare(i, w.size(), w) == 0)
                reachable[i + w.size()] = true;
    }
    return reachable.back();
}
int main() {
    assert((segment("applepenapple", {"apple", "pen"})));
    assert((!segment("catsandog", {"cats", "dog", "sand", "and", "cat"})));
    assert((segment("", {})));
    assert((segment("cars", {"car", "ca", "rs"})));
    cout << "All checks passed\n";
}
