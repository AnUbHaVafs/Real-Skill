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


// Optimization: compute rev strings arr[] as pre-computation.
int n;
vector<string> v;
vector<int> cost;
vector<vector<ll>> dp;

ll rec(int level, int is_rev){
    if(level==n){
        return 0ll;
    }
    if(dp[level][is_rev]!=-1){
        return dp[level][is_rev];
    }

    ll ans = LLINF;
    string curr = v[level];
    string curr_rev = curr;
    string prev = v[level-1];
    reverse(ALL(curr_rev));
    if(is_rev){
        reverse(ALL(prev));
    }
    if(curr>=prev){
        ans = min(ans, 0ll + rec(level+1, 0));
    }
    if(curr_rev>=prev){
        ans = min(ans, cost[level] + rec(level+1, 1));
    }
    if(curr<prev && curr_rev<prev){ // for readibility - not needed by default ans is LLINF.
        ans = LLINF;
    }
    return dp[level][is_rev] = ans;
}

void solve()
{
    cin>>n;
    cost.resize(n);
    v.resize(n);
    dp.assign(n, vector<ll>(2,-1));
    for(int i=0;i<n;i++){
        cin>>cost[i];
    }
    for(int i=0;i<n;i++){
        cin>>v[i];
    }
    ll res = LLINF;
    res = min(rec(1,0), cost[0] + rec(1,1));
    cout<<(res==LLINF ? -1 : res)<<endl;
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