#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
const int mod = 1e9 + 7;

string s, t;
int n, m;
int dp[505][505];

int rec(int i, int j)
{
    if (i == n || j == m)
    {
        return max(n - i, m - j);
    }
    if (dp[i][j] != -1)
    {
        return dp[i][j];
    }
    int ans = 1e9;
    if (s[i] == t[j])
    {
        ans = min(ans, 0 + rec(i + 1, j + 1));
    }
    else
    {
        // replace
        ans = min(ans, 1 + rec(i + 1, j + 1));
        // delete
        ans = min(ans, 1 + rec(i + 1, j));
        // insert
        ans = min(ans, 1 + rec(i, j + 1));
    }
    return dp[i][j] = ans;
}

void solve()
{
    cin >> s >> t;
    n = s.length(), m = t.length();
    SET(dp);
    int minOps = rec(0, 0);
    // int deletions = n-minOps;
    // int insertions = m-minOps;
    cout << minOps << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt = 1;
    // cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}