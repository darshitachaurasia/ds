#include <iostream>
#include <vector>
#include <cstring>
using namespace std;

int dp[105][105][10005];

int solve(int i, int bag, int sum, const vector<int> &arr) {
    if (bag < 0 || sum < 0)
        return 0;

    if (i < 0)
        return (bag == 0 && sum == 0);

    if (dp[i][bag][sum] != -1)
        return dp[i][bag][sum];

    int take = solve(i - 1, bag - 1, sum - arr[i], arr);
    int notTake = solve(i - 1, bag, sum, arr);

    return dp[i][bag][sum] = take + notTake;
}

int main() {
    int W;
    cin >> W;

    int N, X;
    cin >> N >> X;

    vector<int> A(N);
    for (int i = 0; i < N; i++)
        cin >> A[i];

    memset(dp, -1, sizeof(dp));

    cout << solve(N - 1, X, W, A) << endl;

    return 0;
}
