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
int n, m;
int grid[1001][1001];
int dp[1001][1001];
// int maxSide = 0;
const int inf = 1e9;

int rec(int i, int j, int &maxSide){ // rec(i,j)->max side of a square poss. ending at (i,j) from (0,0)
    if(i<0 || j<0){
        return 0;
    }
    // cache check
    if(dp[i][j]!=-1){
        return dp[i][j];
    }

    int ans=0;
    if(grid[i][j]==0){
        ans = 0;
        rec(i,j-1,maxSide); // V.IMP. (In case of max/min pb rather than # pbs. we still need to explore the at all prev config/level even if we can't extend prev_ans with curr level or curr level is invalid otherwise we would miss lot of states (ans) uncalculated - WA)
        rec(i-1,j,maxSide);
        rec(i-1,j-1,maxSide);
    }
    else{
        ans = 1 + min({rec(i,j-1,maxSide), rec(i-1,j,maxSide), rec(i-1,j-1,maxSide)});
    }
    maxSide = max(maxSide, ans);
    return dp[i][j] = ans;
}
void solve()
{
    cin>>n>>m;
    for(int i=0; i<n;i ++){
        for(int j=0; j<m; j++){
            cin>>grid[i][j];
        }
    }
    // form 2
    SET(dp);
    int maxSide = 0;
    rec(n-1,m-1, maxSide);
    cout<<(maxSide*maxSide)<<endl;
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