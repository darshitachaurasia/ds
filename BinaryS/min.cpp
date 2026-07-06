#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

typedef long long ll;

struct Student {
    ll a, b;
};

int main() {
    int n;
    cin >> n;

    vector<Student> students(n);

    for (int i = 0; i < n; i++) {
        cin >> students[i].a >> students[i].b;
    }

    // Sort by (a - b) in decreasing order
    sort(students.begin(), students.end(), [](const Student &x, const Student &y) {
        return (x.a - x.b) > (y.a - y.b);
    });

    ll ans = 0;

    for (int i = 0; i < n; i++) {
        // Position = i + 1
        ans += students[i].a * i;
        ans += students[i].b * (n - i - 1);
    }

    cout << ans << '\n';

    return 0;
}