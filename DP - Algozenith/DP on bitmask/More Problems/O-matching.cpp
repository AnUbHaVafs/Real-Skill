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

#define int ll

int n;
int arr[21][21];
int dp[(1<<21)];

// TC = O(2^n * n)
int rec(int mask){
    int level = __builtin_popcount(mask);
    if(mask==((1<<n)-1)){
        return 1;
    }
    if(dp[mask]!=-1){
        return dp[mask];
    }
    int ans = 0;
    // over all womens not paired-up yet
    for(int j=0; j<n; j++){
        if((mask&(1<<j))==0 && arr[level][j]){
            ans += rec(mask|(1<<j));
            ans %= MOD;
        }
    }
    ans = (ans+MOD)%MOD;
    return dp[mask] = ans;
}

void solve()
{
    cin>>n;
    for(int i=0;i<n; i++){
        for(int j=0;j<n;j++){
            cin>>arr[i][j];
        }
    }
    SET(dp);
    cout<<rec(0)<<endl;
}

signed main()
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