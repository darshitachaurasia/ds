// Find the shortest substring covering all required bytes
// Track missing copies including duplicates. Shrink a valid window until it loses a required copy.
// O(n + m) time and constant alphabet space. Return the earliest minimum or an empty string.
// Run: g++ -std=c++17 cover_pattern.cpp -o check && ./check
#include <cassert>
#include <climits>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
string cover(const string &s, const string &pattern) {
    if (pattern.empty())
        return {};
    VI need(256);
    for (unsigned char c : pattern)
        ++need[c];
    int left = 0, missing = pattern.size(), length = INT_MAX, start = 0;
    for (int right = 0; right < int(s.size()); right++) {
        if (need[(unsigned char)s[right]]-- > 0)
            --missing;
        while (!missing) {
            if (right - left + 1 < length) {
                length = right - left + 1;
                start = left;
            }
            if (++need[(unsigned char)s[left++]] > 0)
                ++missing;
        }
    }
    return length == INT_MAX ? "" : s.substr(start, length);
}
int main() {
    assert((cover("ADOBECODEBANC", "ABC") == "BANC"));
    assert((cover("aaab", "aab") == "aab"));
    assert((cover("ab", "aa").empty()));
    assert((cover("abxa", "").empty()));
    assert((cover("abxba", "ab") == "ab"));
    cout << "All checks passed\n";
}
