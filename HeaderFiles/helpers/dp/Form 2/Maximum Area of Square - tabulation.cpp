#include <bits/stdc++.h>
using namespace std;

#define int long long
int dp[1005][1005];
bool grid[1005][1005];
signed main(){
   ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
   int t;
   cin >> t;
   while(t--) {
       int n, m;
       cin >> n >> m;
       for (int i = 0; i < n; ++i) {
           for (int j = 0; j < m; ++j) {
               cin >> grid[i][j];
           }
       }
       for (int i = 0; i <= n; ++i) {
           for (int j = 0; j <= m; ++j) {
               dp[i][j] = 0;
           }
       }
       int ans = 0;
       for (int i = 1; i <= n; ++i) {
           for (int j = 1; j <= m; ++j) {
               if(grid[i-1][j-1]) {
                   dp[i][j] = min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]}) + 1;
               }
               ans = max(ans, dp[i][j]);
           }
       }
       cout << ans*ans << "\n";
   }
   return 0;
}