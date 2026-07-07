#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const long long INF = 1e18;

int solve(int n, int k, vector<int>& a) {
    vector<vector<long long>> dp(k + 1, vector<long long>(2, -1e18));
    dp[0][0] = 0;

    for (int i = 0; i < n; ++i) {
        vector<vector<long long>> next_dp(k + 1, vector<long long>(2, -1e18));
        for (int j = 0; j <= k; ++j) {
            if (dp[j][0] != -1e18) {
                next_dp[j][0] = max(next_dp[j][0], dp[j][0] + a[i]);
                if (j + 1 <= k) {
                    next_dp[j + 1][1] = max(next_dp[j + 1][1], dp[j][0] - a[i]);
                }
            }
            if (dp[j][1] != -1e18) {
                next_dp[j][1] = max(next_dp[j][1], dp[j][1] - a[i]);
                next_dp[j][0] = max(next_dp[j][0], dp[j][1] + a[i]);
                if (j + 1 <= k) {
                    next_dp[j + 1][1] = max(next_dp[j + 1][1], dp[j][1] - a[i]);
                }
            }
        }
        dp = next_dp;
    }

    long long max_sum = -1e18;
    for (int j = 0; j <= k; ++j) {
        max_sum = max({max_sum, dp[j][0], dp[j][1]});
    }

    return (int)max_sum;
}


int main() {
    int n, k;
    if (!(cin >> n >> k)) return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<vector<long long>> dp(k + 1, vector<long long>(2, -INF));
    dp[0][0] = 0;

    for (int i = 0; i < n; ++i) {
        vector<vector<long long>> next_dp(k + 1, vector<long long>(2, -INF));
        for (int j = 0; j <= k; ++j) {
            if (dp[j][0] != -INF) {
                next_dp[j][0] = max(next_dp[j][0], dp[j][0] + a[i]);
                if (j + 1 <= k) {
                    next_dp[j + 1][1] = max(next_dp[j + 1][1], dp[j][0] - a[i]);
                }
            }
            if (dp[j][1] != -INF) {
                next_dp[j][1] = max(next_dp[j][1], dp[j][1] - a[i]);
                next_dp[j][0] = max(next_dp[j][0], dp[j][1] + a[i]);
                if (j + 1 <= k) {
                    next_dp[j + 1][1] = max(next_dp[j + 1][1], dp[j][1] - a[i]);
                }
            }
        }
        dp = next_dp;
    }

    long long max_sum = -INF;
    for (int j = 0; j <= k; ++j) {
        max_sum = max({max_sum, dp[j][0], dp[j][1]});
    }

    cout << max_sum << endl;

    return 0;
}
