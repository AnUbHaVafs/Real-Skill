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
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
#define printArr(arr, n)        \
    do {                        \
        for(int i = 0; i < n; i++) \
            cout << arr[i] << " "; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

string s;
int n;
int m = 3;
string t1="011";
string t2="110";
int dp[100100][4][4];

int rec(int i, int j, int k)
{
    // already formed forbidden subsequence
    if (j == 3 || k == 3)
        return 1e9;

    if (i == n)
        return 0;

    int &ans = dp[i][j][k];

    if (ans != -1)
        return ans;

    ans = 1e9;

    // try putting '0'
    {
        int nj = j;
        int nk = k;

        if (j < 3 && t1[j] == '0')
            nj++;

        if (k < 3 && t2[k] == '0')
            nk++;

        int cost = (s[i] != '0');

        ans = min(ans, cost + rec(i + 1, nj, nk));
    }

    // try putting '1'
    {
        int nj = j;
        int nk = k;

        if (j < 3 && t1[j] == '1')
            nj++;

        if (k < 3 && t2[k] == '1')
            nk++;

        int cost = (s[i] != '1');

        ans = min(ans, cost + rec(i + 1, nj, nk));
    }

    return ans;
}

void solve()
{
    cin>>s;
    n = s.length();
    SET(dp);
    cout<<rec(0,0,0)<<endl;
}

int main()
{
    IOS
    int tt = 1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}