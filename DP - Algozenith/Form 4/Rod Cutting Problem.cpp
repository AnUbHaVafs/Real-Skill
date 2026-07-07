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

int x[1001];
int dp[1001][1001];

int rec(int l, int r){
    // pruning
    // base case
    if(l+1==r){
        return 0;
    }
    // cache check
    if(dp[l][r]!=-1){
        return dp[l][r];
    }
    // compute & transitions
    int ans = INF;
    for(int m=l+1; m<=r-1; m++){
        ans = min(ans, (x[r]-x[l]) + rec(l,m) + rec(m,r));
    }

    // save and return
    return dp[l][r] = ans;
}

int minCost(int n, vector<int>& cuts) {
    sort(ALL(cuts));
    int sz = cuts.size();
    x[0] = 0;
    for(int i=1; i<=sz; i++){
        x[i] = cuts[i-1];
    }
    x[sz+1] = n;
    SET(dp);
    return rec(0,sz+1);
}

void solve()
{
    int n;
    cin>>n;
    vector<int> cuts;
    int i;
    while(cin>>i){
        cuts.pb(i);
    }
    cout<<minCost(n, cuts);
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