// Measure the longest substring without repeated bytes
// Jump past the previous occurrence of each incoming byte. Never move the left edge backward.
// O(n) time and O(1) space for an eight-bit alphabet.
// Run: g++ -std=c++17 unique_span.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
int uniqueSpan(const string &s) {
    VI last(256, -1);
    int left = 0, best = 0;
    for (int i = 0; i < int(s.size()); i++) {
        unsigned char c = s[i];
        left = max(left, last[c] + 1);
        last[c] = i;
        best = max(best, i - left + 1);
    }
    return best;
}
int main() {
    assert((uniqueSpan("abba") == 2));
    assert((uniqueSpan("dvdf") == 3));
    assert((uniqueSpan("") == 0));
    assert((uniqueSpan("zzzz") == 1));
    assert((uniqueSpan("a b!") == 4));
    cout << "All checks passed\n";
}
