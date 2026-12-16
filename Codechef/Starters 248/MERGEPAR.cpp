#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;

        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++)
            cin >> a[i];

        vector<vector<ll>> dp(n + 1, vector<ll>(2, 0));
        dp[0][0] = 1;

        for (int i = 1; i <= n; i++) {
            if (a[i] % 2 == 0) {
                dp[i][0] = (2LL * dp[i - 1][0] + dp[i - 1][1]) % MOD;

                if (i == 1) {
                    dp[i][0] = (dp[i][0] - dp[i - 1][0] + MOD) % MOD;
                }
            } else {
                dp[i][1] = (dp[i - 1][0] + dp[i - 1][1]) % MOD;

                if (i > 1 && (a[i - 1] % 2 == 1)) {
                    dp[i][0] = (2LL * dp[i - 2][0] + dp[i - 2][1]) % MOD;

                    if (i == 2) {
                        dp[i][0] = (dp[i][0] - dp[i - 2][0] + MOD) % MOD;
                    }
                }
            }
        }

        cout << (dp[n][0] + dp[n][1]) % MOD << '\n';
    }

    return 0;
}