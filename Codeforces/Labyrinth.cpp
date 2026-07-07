#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second

// wrong interpreted

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m;
    cin >> n >> m;
    int si, sj;
    cin >> si >> sj;
    int x, y;
    cin >> x >> y;
    vector<vector<char>> grid(n, vector<char>(m));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
        }
    }
    // simple bfs
    queue<pair<int, int>> que;
    vector<vector<bool>> vis(n, vector<bool>(m, false));
    // convert 1-based to 0-based
    si -= 1;
    sj -= 1;
    int maxL = max(0, sj - x);     // pos>=maxL
    int maxR = min(m - 1, sj + y); // pos<=maxR
    int rightMoves = 0;
    int leftMoves = 0;
    que.push({si, sj});
    vis[si][sj] = true;
    while (!que.empty())
    {
        auto currPos = que.front();
        que.pop();
        int i = currPos.first;
        int j = currPos.second;
        cout<<i<<j<<endl;
        for (int di = -1; di <= 1; di++)
        {
            for (int dj = -1; dj <= 1; dj++)
            {
                if (di * di + dj * dj == 1)
                {
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && nj >= 0 && ni < n && nj < m)
                    {
                        if (grid[ni][nj] != '*' && !vis[ni][nj])
                        {
                            if (di == 0 && dj == -1)
                            {
                                if (leftMoves + 1 <= x){
                                    que.push({ni, nj});
                                    vis[ni][nj] = true;
                                    leftMoves++;
                                }
                            }
                            else if (di == 0 && dj == 1)
                            {
                                if (rightMoves + 1 <= y){
                                    que.push({ni, nj});
                                    vis[ni][nj] = true;
                                    rightMoves++;
                                }
                                    
                            }
                            else
                            {
                                que.push({ni, nj});
                                vis[ni][nj] = true;
                            }
                        }
                    }
                }
            }
        }
    }
    int cntOfReachables = 0;
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            // cout<< (vis[i][j] ? 1 : 0)<<" ";
            if (vis[i][j])
                cntOfReachables++;
        }
        cout << endl;
    }
    cout << cntOfReachables << endl;
    return 0;
}