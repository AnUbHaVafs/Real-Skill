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

int n,k;
int arr[1001];
int dp[1001][1001];

// what is the min sum we can get by decomposing the arr[0...i] into j subarrys and taking their mins
int rec(int i, int x){
    // pruning
    if(x<0){
        return 1e9;
    }
    // base case
    if(i==-1){ // starting of another subarr at -1
        if(x==0){
            return 0;
        }
        else{
            return 1e9;
        }
    }
    // cache check
    if(dp[i][x]!=-1){
        return dp[i][x];
    }
    // compute & transitions
    int ans = 1e9;
    int min_seen = arr[i];
    for(int j=i-1; j>=-1; j--){// j: represents starting of another subarr
        ans = min(ans, rec(j, x-1) + min_seen);
        min_seen = min(min_seen, arr[j]); // running min from right to left iteration // TRICK
    }
    // save & return
    return dp[i][x] = ans;

}

void solve()
{
    cin>>n>>k;
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    SET(dp);
    cout<<rec(n-1,k)<<endl;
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