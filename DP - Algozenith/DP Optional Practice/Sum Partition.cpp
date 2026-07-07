#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

ll dp[5001][5001], mod = 1e9 + 7;
ll rec(int n, int k) {
    if (n == 0)return 1;
    if (n < 0 || k == 0)return 0;
    auto &ans = dp[n][k];
    if (ans != -1)return ans;
    ans = rec(n - k, k);
    (ans += rec(n, k - 1)) %= mod;
    return ans;
}
void solve() {
    memset(dp, -1, sizeof(dp));
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        cout << rec(n - k, k) << endl;
    }
}
int main() {
    ios_base :: sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(nullptr);

#ifdef Mastermind_
    freopen("input.txt", "r", stdin); \
    freopen("output.txt", "w", stdout);
#endif
    int t = 1;
    // int i = 1;
    // cin >> t;
    while (t--) {
        // cout << "Case #" << i << ": ";
        solve();
        // i++;
    }
    return 0;
}