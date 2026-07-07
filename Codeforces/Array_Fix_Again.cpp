#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n;
        cin >> n;
        vector<string> grid(2);
        cin >> grid[0] >> grid[1];
        vector<vector<int>> was(2, vector<int>(n, 0));
        was[0][0] = 1;
        vector<pair<int, int>> que;
        que.emplace_back(0, 0);
        for (int it = 0; it < que.size(); it++)
        {
            int i = que[it].first;
            int j = que[it].second;
            for (int di = -1; di <= 1; di++)
            {
                for (int dj = -1; dj <= 1; dj++)
                {
                    if (di * di + dj * dj == 1)
                    {
                        int ni = i + di;
                        int nj = j + dj;
                        if (ni >= 0 && nj >= 0 && ni < 2 && nj < n)
                        {
                            nj += (grid[ni][nj] == '<' ? -1 : 1);
                            if (!was[ni][nj])
                            {
                                que.emplace_back(ni, nj);
                                was[ni][nj] = true;
                            }
                        }
                    }
                }
            }
        }
        cout << (was[1][n - 1] ? "YES" : "NO") << endl;
    }
    return 0;
}