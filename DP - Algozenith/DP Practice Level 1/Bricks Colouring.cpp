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
#define int long long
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

int n,m,k;
int dp[2006][2006];

int rec(int level,int left){
    if(level==n){
        return (left==0); // we must use exactly k changes
    }

    if(dp[level][left]!=-1) return dp[level][left];

    int ans = 0;
    // no change
    ans = (ans + rec(level+1, left)) % MOD;
    // change
    if(left > 0){
        ans = (ans + (m-1) * rec(level+1, left-1) % MOD) % MOD;
    }

    return dp[level][left] = ans;
}


void solve(){
    cin>>n>>m>>k;
    SET(dp);
    // first brick has M choices
    int ans = (m * rec(1, k)) % MOD;
    // ans is for 0-index but we are saying if 0-index has m color choices and
    // get ans from 1th index rec(1,k) -> from 1 index we have 2 choice either
    // use same color(1-choice) or diff color (m-1) choice which is rec designed for.
    // therefore at base-case is also not ast last index but at len when arr is over.
    // V.Imp. 3-observations - 
    // 1. starting next index rather than initial index bc we need to account for what is prev_taken + 
    // 2. if equal then 1-choice else m-1 choices, 
    // 3. Base case at len n not at last index n-1
    cout<<ans<<"\n";
}

signed main()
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