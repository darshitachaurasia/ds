// Remove k digits to obtain the smallest decimal number
// Drop larger preceding digits while possible. Spend any remaining removals at the end.
// O(n) time and space. Input contains decimal digits and k is nonnegative.
// Run: g++ -std=c++17 remove_digits.cpp -o check && ./check
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;
string smallest(const string &digits, int k) {
    if (k >= int(digits.size()))
        return "0";
    string result;
    for (char c : digits) {
        while (k > 0 && !result.empty() && result.back() > c) {
            result.pop_back();
            --k;
        }
        result.push_back(c);
    }
    result.resize(result.size() - k);
    auto first = result.find_first_not_of('0');
    return first == string::npos ? "0" : result.substr(first);
}
int main() {
    assert((smallest("1432219", 3) == "1219"));
    assert((smallest("10200", 1) == "200"));
    assert((smallest("10", 2) == "0"));
    assert((smallest("112", 1) == "11"));
    assert((smallest("000", 0) == "0"));
    cout << "All checks passed\n";
}
