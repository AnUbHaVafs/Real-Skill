#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
int n, m;
map<int, int> dp[1001]; // dp[column][mask]

void dfs(int col, int curr_mask, int next_mask, int i, int ways)
{
    if (i == n)
    {
        dp[col + 1][next_mask] = (dp[col + 1][next_mask] + ways) % MOD;
        return;
    }

    if ((curr_mask >> i) & 1)
    {
        // current cell is filled, go to next row
        dfs(col, curr_mask, next_mask, i + 1, ways);
    }
    else
    {
        // Try vertical placement (2x1)
        if (i + 1 < n && !((curr_mask >> (i + 1)) & 1))
        {
            dfs(col, curr_mask, next_mask, i + 2, ways);
        }
        // Try horizontal placement (1x2)
        dfs(col, curr_mask, next_mask | (1 << i), i + 1, ways);
    }
}

int main()
{
    cin >> n >> m;

    dp[0][0] = 1; // Base case: no cells filled at column 0

    for (int col = 0; col < m; ++col)
    {
        for (auto it = dp[col].begin(); it != dp[col].end(); ++it)
        {
            int mask = it->first;
            int ways = it->second;
            dfs(col, mask, 0, 0, ways);
        }
    }

    cout << dp[m][0] << endl;
    return 0;
}
