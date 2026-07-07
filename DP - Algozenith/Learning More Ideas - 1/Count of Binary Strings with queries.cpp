#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define ALL(x) (x).begin(), (x).end()
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
#define mp(x, y) make_pair(x, y)
#define two(X) (1 << (X))
#define IOS                  \
    ios::sync_with_stdio(0); \
    cin.tie(0);              \
    cout.tie(0);
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int n;
string t = "0100";
int dp[1001000][5];

// caching dp across queries. Making rec. independent of query variables here it is n len. So, from end and also match from end.

int rec(int level, int state)
{
    if (level == 0)
        return 1;
    if (dp[level][state] != -1)
    {
        return dp[level][state];
    }
    int ans = 0;
    if (state == 0)
    {
        ans = rec(level - 1, 1) % MOD + rec(level - 1, 0) % MOD;
    }
    else if (state == 1)
    {
        ans = rec(level - 1, 2) % MOD + rec(level - 1, 0) % MOD;
    }
    else if (state == 2)
    {
        ans = rec(level - 1, 3) % MOD + rec(level - 1, 2) % MOD;
    }
    else if (state == 3)
    {
        ans = rec(level - 1, 0) % MOD;
    }
    ans %= MOD;
    return dp[level][state] = ans;
}

void solve()
{
    cin >> n;
    cout << rec(n, 0) << endl;
}

int main()
{
    IOS int tt;
    cin >> tt;
    SET(dp);
    while (tt--)
    {
        solve();
    }
    return 0;
}