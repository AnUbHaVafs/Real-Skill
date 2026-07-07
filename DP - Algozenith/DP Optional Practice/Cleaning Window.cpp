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

int n,m;
unordered_map<int, pair<int,int>> windowPos;

void rec(int i, int j, vector<vector<int>> &dp, vector<vector<int>> &window){
    if(i<0 || i>=n || j<0 || j>=m){
        return;
    }

    if(dp[i][j]==-1){
        dp[i][j] = 0;
        rec(i+1, j-1, dp, window);
        rec(i+1, j,  dp, window);
        rec(i+1, j+1, dp, window);
    }
    return;
}
// Start from last cleaned windows
void solve()
{
    cin>>n>>m;
    vector<vector<int>> window(n, vector<int>(m));
    vector<vector<int>> dp(n, vector<int>(m, -1));
    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            cin>>window[i][j];
            windowPos[window[i][j]] = {i,j};
        }
    }
    for(int turn=n*m; turn>=1; turn--){
        int i = windowPos[turn].first;
        int j = windowPos[turn].second;
        // cout<<turn<<" "<<i<<" "<<j<<endl;
        if(dp[i][j]==-1){
            dp[i][j] = 1;
            rec(i+1,j-1, dp, window);
            rec(i+1,j, dp, window);
            rec(i+1,j+1, dp, window);
        }
    }

    for(int i=0; i<n; i++){
        for(int j=0; j<m; j++){
            cout<<dp[i][j];
        }cout<<endl;
    }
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