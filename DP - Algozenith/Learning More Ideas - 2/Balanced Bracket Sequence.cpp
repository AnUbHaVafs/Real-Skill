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
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

string s;
int n;
vector<vector<int>> dp;

int rec(int level, int opb_left){
    if(opb_left<0)return 0;
    if(level==n){
        return opb_left==0;
    }
    if(dp[level][opb_left]!=-1){
        return dp[level][opb_left];
    }
    int ans = 0;
    if(s[level]=='('){
        ans += rec(level+1, opb_left+1)%MOD;
    }
    else if(s[level]==')'){
        ans += rec(level+1, opb_left-1)%MOD;
    }
    else{
        ans += rec(level+1, opb_left+1)%MOD + rec(level+1, opb_left-1)%MOD;
    }
    ans %= MOD;
    return dp[level][opb_left] = ans;
}

void solve()
{
    cin>>s;
    n = s.length();
    vector<vector<int>> dp1(n+1, vector<int>(n+1,-1));
    dp = dp1;
    cout<<rec(0,0)<<endl;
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