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

void solve()
{
  string s;
  cin>>s;
  int n = s.size();
  
  vector<vector<ll>> dp(n, vector<ll>(n,0));
  
  // base cases for len==1;
  for(int i=0;i<n;i++){
    dp[i][i] = 1;
  }
  
  // tabulation from small to large
  for(int len=2;len<=n;len++){
    for(int i=0; i+len-1<n; i++){
      // match
      int j = i+len-1;
      if(s[i]==s[j]){
        dp[i][j] = dp[i+1][j]%MOD + dp[i][j-1]%MOD + 1ll; // aPa + aa(if matches)
      }
      else{
        dp[i][j] = dp[i+1][j]%MOD + dp[i][j-1]%MOD - dp[i+1][j-1]%MOD;
      }
      dp[i][j]%=MOD;
      if(dp[i][j]<0){
        dp[i][j]+=MOD;
      }
    }
  }
  cout<<dp[0][n-1]<<endl;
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