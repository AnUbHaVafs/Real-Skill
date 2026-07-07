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
const int mod = 1e9 + 7;
string x,y;
int n ,m;
int dp[1005][1005];
// int back[1005][1005];
int rec(int i, int j){
    if(i==n || j==m){
        return 0;
    }
    // cache check
    if(dp[i][j]!=-1){
        return dp[i][j];
    }
    int ans = 0;
    if(x[i]==y[j]){
        ans = max(ans, 1 + rec(i+1, j+1));
    }
    else{
        ans = 0;
    }
    rec(i+1,j);
    rec(i, j+1);
    return dp[i][j] = ans;
}

void solve()
{
    cin>>x>>y;
    n = x.length(), m = y.length();
    // cout<<"he";
    SET(dp);
    // SET(back);
    rec(0,0);
    int maxLen=0;
    for(int i=0; i<1005; i++){
        for(int j=0; j<1005; j++){
            maxLen = max(maxLen, dp[i][j]);
        }
    }
    cout<<maxLen<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        // while(cin>>x && cin>>y){
            solve();
        // }
    }
    return 0;
}