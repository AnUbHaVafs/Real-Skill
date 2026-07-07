#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
const int mod = 1e9+7;

// 1≤n,m≤200

void solve()
{
    int n, m;
    cin>>n>>m;
    bool grid[n][m];
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            cin>>grid[i][j];
        }
    }
    int ans = 0;
    int dp[n][m]; // dp[i][j] -> maximum width of 1's that can be formed at ith row ending at jth column
    memset(dp,0,sizeof(dp));
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            if(grid[i][j]){
                dp[i][j] = j==0 ? 1 : 1+dp[i][j-1];
                int width = dp[i][j];
                for(int k=i; k>=0; k--){
                    width = min(width, dp[k][j]);
                    ans = max(ans, width*(i-k+1));
                }
            }
        }
    }
    cout<<ans<<"\n";
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}