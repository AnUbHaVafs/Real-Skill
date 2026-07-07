#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second

bool isSameDirn(int di, int dj, char dirn)
{
    switch (dirn)
    {
    case '0':
        return (di == -1 && dj == 0);
    case '1':
        return (di == -1 && dj == 1);
    case '2':
        return (di == 0 && dj == 1);
    case '3':
        return (di == 1 && dj == 1);
    case '4':
        return (di == 1 && dj == 0);
    case '5':
        return (di == 1 && dj == -1);
    case '6':
        return (di == 0 && dj == -1);
    case '7':
        return (di == -1 && dj == -1);
    }
}

void zeroOneBfs(int r, int c, vector<vector<char>> &mp)
{
    deque<pair<int, int>> q;
    vector<vector<int>> dis(r, vector<int>(c, r * c));
    q.push_front({0, 0});
    dis[0][0] = 0;
    while (!q.empty())
    {
        auto curr = q.front();
        q.pop_front();
        int i = curr.first;
        int j = curr.second;
        for (int di = -1; di <= 1; di++)
        {
            for (int dj = -1; dj <= 1; dj++)
            {
                if (di * di + dj * dj == 1)
                {
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && nj >= 0 && ni < r && nj < c)
                    {
                        if (mp[i][j] == mp[ni][nj])
                        {
                            if (dis[ni][nj] > dis[i][j])
                            {
                                dis[ni][nj] = dis[i][j];
                                q.push_front({ni, nj});
                            }
                        }
                        else
                        {
                            if (dis[ni][nj] > dis[i][j] + 1)
                            {
                                dis[ni][nj] = dis[i][j] + 1;
                                q.push_back({ni, nj});
                            }
                        }
                    }
                }
            }
        }
    }
    cout << dis[r - 1][c - 1] << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;
    while (tt--)
    {
        int r, c;
        cin >> r >> c;
        vector<vector<char>> mp(r, vector<char>(c));
        for (int i = 0; i < r; i++)
        {
            for (int j = 0; j < c; j++)
            {
                cin >> mp[i][j];
            }
        }
        zeroOneBfs(r, c, mp);
    }
    return 0;
}