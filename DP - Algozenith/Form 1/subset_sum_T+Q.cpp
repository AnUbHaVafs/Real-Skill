#include <bits/stdc++.h>
using namespace std;

int N;
int X[101];
int dp[101][100001];

int rec(int level, int left)
{
    // pruning
    if (left < 0)
    {
        return 0;
    }
    // base case
    if (level == N)
    {
        if (left == 0)
        {
            return 1;
        }
        else
            return 0;
    }
    // cache check
    if (dp[level][left] != -1)
        return dp[level][left];
    // compute and transitions
    int ans = 0;
    if (rec(level + 1, left) == 1)
    {
        ans = 1;
    }
    else if (rec(level + 1, left - X[level]))
    {
        ans = 1;
    }
    // save and return
    return dp[level][left] = ans;
}

int main()
{
    int n;
    cin >> n;
    N = n;
    for (int i = 0; i < n; i++)
    {
        cin >> X[i];
    }
    memset(dp, -1, sizeof(dp)); // O(#S) + (O(#dp)= O(S)(1 + O(#T))) 
    int Q;
    cin>>Q;
    while(Q--){
        int T;
        cin >> T;
        cout << rec(0, T);
    }
    return 0;
}

// thinking

// 1. form 1
// 2. states and meaning:
/// dp(level,left) --> is there a subset from [level ... N-1] with sum left = 0/1
// 3. transitions --> dp(level, left) -- > dp(level+1, left) // don't take, dp(level+1, left-x[level]) // take
// 4. Check TC --> N*max(i)*N ==> N*T
// 5. code