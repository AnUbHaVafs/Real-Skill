#include <bits/stdc++.h>
using namespace std;

int n;
int a, b, c;
const int MIN = -1e9;
int dp[100100];

int rec(int level)
{
    // pruning
    // base case
    if (level == n + 1)
    {
        return 0;
    }
    else if (level > n + 1)
    {
        return MIN;
    }
    // cache check
    if(dp[level]!=-1){
        return dp[level];
    }
    // compute and transition
    int ans = 0;
    ans = max({rec(level + a) + 1, rec(level + b) + 1, rec(level + c) + 1});
    // save and return
    return dp[level] = ans;
}

void solve()
{
    cin >> n >> a >> b >> c;
    // cout<<n<<a<<b<<c<<endl;
    memset(dp,-1, sizeof(dp));

    dp[n+1]=0;
    // for(int )




    cout << rec(1);
}

int main()
{
    int tt = 1;
    // cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}