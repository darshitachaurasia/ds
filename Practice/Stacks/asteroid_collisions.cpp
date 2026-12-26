// Simulate collisions between oppositely moving asteroids
// Only a positive survivor followed by a negative arrival can collide. Resolve until stable.
// O(n) time and space for nonzero signed sizes moving at equal speed.
// Run: g++ -std=c++17 asteroid_collisions.cpp -o check && ./check
#include <cassert>
#include <climits>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;
using VI = vector<int>;
VI survivors(const VI &bodies) {
    VI result;
    for (int x : bodies) {
        bool alive = true;
        while (alive && x < 0 && !result.empty() && result.back() > 0) {
            long long sum = 1LL * result.back() + x;
            if (sum <= 0)
                result.pop_back();
            if (sum >= 0)
                alive = false;
        }
        if (alive)
            result.push_back(x);
    }
    return result;
}
int main() {
    assert((survivors({5, 10, -5}) == VI{5, 10}));
    assert((survivors({8, -8}).empty()));
    assert((survivors({10, 2, -5}) == VI{10}));
    assert((survivors({-1, 2}) == VI{-1, 2}));
    assert((survivors({INT_MAX, INT_MIN}) == VI{INT_MIN}));
    cout << "All checks passed\n";
}
