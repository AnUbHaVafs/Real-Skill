#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;

void solve() {
    string S;
    cin >> S;
    int n = S.size();

    vector<int> dp(n + 1); // dp[i]: number of distinct subsequences till index i-1
    dp[0] = 1; // Empty subsequence

    unordered_map<char, int> lastPos; // Stores the last occurrence index (1-based for dp array)

    for (int i = 1; i <= n; i++) {
        char c = S[i - 1];

        // Double the number of subsequences by adding S[i-1] to all previous subsequences
        dp[i] = (2LL * dp[i - 1]) % MOD;

        if (lastPos.find(c) != lastPos.end()) {
            int lastIndex = lastPos[c];
            // Subtract the number of subsequences that were already counted before c was last added
            dp[i] = (dp[i] - dp[lastIndex - 1] + MOD) % MOD;
        }

        // Update last occurrence (1-based index because dp array is 1-based)
        lastPos[c] = i;
    }

    // Subtract 1 if you want to exclude the empty subsequence, else just return dp[n]
    cout << (dp[n] % MOD);
}

int main() {
    int tt;
    cin >> tt;
    while (tt--) {
        solve();
        if (tt != 0) cout << endl;
    }
    return 0;
}
