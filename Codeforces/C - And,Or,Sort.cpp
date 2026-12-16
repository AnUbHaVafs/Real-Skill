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
#define el '\n'
#define yes cout << "YES" << el
#define no cout << "NO" << el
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


int n;
string s;
int dp[200100][3][3][3];

int rec(int level, int pX, int pA, int pV){
    if(level==n)return 0;
    if(dp[level][pX][pA][pV]!=-1){
        return dp[level][pX][pA][pV];
    }

    int curr = s[level]-'0';
    int ans = INF;
    // as it is if same
    if(curr>=pV){
        ans = min(ans, rec(level+1, (pX^curr), (pA&curr), curr));
    }

    // change
    int opp = 1 - curr;
    if(pX==opp || pA==opp){
        if(pX==opp){
            ans = min(ans, 1 + rec(level+1, (pX^opp), pA, opp));
        }
        else{
            ans = min(ans, 1 + rec(level+1, pX, (pA&opp), opp));
        }
    }

    return dp[level][pX][pA][pV] = ans;
}

void solve()
{
    cin >> n;
    cin >> s;
    memset(dp, -1, sizeof(dp[0]) * (n + 1)); // only n+1 levels, not all 200100
    cout << rec(1, s[0] - '0', s[0] - '0', s[0] - '0') << endl;
}
int main()
{
    IOS
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}