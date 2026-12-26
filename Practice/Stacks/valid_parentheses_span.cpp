// Measure the longest balanced parentheses substring
// Store unmatched opening positions above a base index. An unmatched close resets the base.
// O(n) time and space for strings consisting only of opening and closing parentheses.
// Run: g++ -std=c++17 valid_parentheses_span.cpp -o check && ./check
#include <algorithm>
#include <cassert>
#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>
using namespace std;
int balanced(const string &s) {
    stack<int> positions;
    positions.push(-1);
    int longest = 0;
    for (int i = 0; i < int(s.size()); i++) {
        if (s[i] == '(') {
            positions.push(i);
            continue;
        }
        positions.pop();
        if (positions.empty())
            positions.push(i);
        else
            longest = max(longest, i - positions.top());
    }
    return longest;
}
int main() {
    assert((balanced(")()())") == 4));
    assert((balanced("(()") == 2));
    assert((balanced("()(())") == 6));
    assert((balanced("") == 0));
    assert((balanced(")))") == 0));
    cout << "All checks passed\n";
}
