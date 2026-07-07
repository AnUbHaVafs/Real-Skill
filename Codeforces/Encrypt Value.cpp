#include <bits/stdc++.h>
using namespace std;
int MOD = pow(10, 9) + 7;

int solve(int i, int S, vector<int> &v, vector<int> &dp)
{
    if (i == v.size())
        return S;
    // take or not_take
    // add or multiply
    if (S <= dp[i])
        return dp[i];
    int addToS = solve(i + 1, S + v[i], v, dp);
    int multiplyToS = solve(i + 1, S * v[i], v, dp);
    return dp[i] = max(addToS, multiplyToS);
}

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n;
        cin >> n;
        vector<int> v(n);
        vector<int> dp(n, -1);
        for (int i = 0; i < n; i++)
            cin >> v[i];
        sort(v.begin(), v.end());
        int S=0;
        for (int i = 0; i < n; i++)
        {
            int addToS = S+v[i];
            int multiplyToS = S*v[i];
            S=max(S,max(addToS,multiplyToS));
        }
        cout << S % MOD << endl;
    }
    return 0;
}