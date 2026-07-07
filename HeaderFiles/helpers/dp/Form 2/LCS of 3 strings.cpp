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

int n1, n2, n3;
string s1, s2, s3;
int dp[101][101][101];

int rec(int i, int j, int k){
    if(i==0 || j==0 || k==0){
        return 0;
    }
    if(dp[i][j][k]!=-1){
        return dp[i][j][k];
    }
    int ans = 0;
    // if all 3 matches
    if(s1[i-1]==s2[j-1] && s2[j-1]==s3[k-1]){
        ans = max(ans, 1 + rec(i-1,j-1,k-1));
    }
    else{
        ans = max(ans, rec(i-1,j,k));
        ans = max(ans, rec(i,j-1,k));
        ans = max(ans, rec(i,j,k-1));
    }
    return dp[i][j][k] = ans;
}

void solve()
{
    cin>>s1>>s2>>s3;
    int n1 = s1.size(), n2 = s2.size(), n3 = s3.size();
    SET(dp);
    cout<<rec(n1, n2, n3)<<endl;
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