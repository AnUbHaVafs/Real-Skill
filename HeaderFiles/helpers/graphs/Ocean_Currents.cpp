#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second

bool isSameDirn(int di, int dj, char dirn){
    switch(dirn){
        case '0':
            return (di==-1 && dj==0);
        case '1':
            return (di==-1 && dj==1);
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

void zeroOneBfs(int r, int c, vector<vector<char>> &mp, int si, int sj, int x, int y)
{
    deque<pair<int, int>> q;
    vector<vector<int>> dis(r, vector<int>(c, r * c));
    q.push_front({si,sj});
    dis[si][sj] = 0;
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
                int ni = i + di;
                int nj = j + dj;
                if (ni >= 0 && nj >= 0 && ni < r && nj < c)
                {
                    if (isSameDirn(di,dj,mp[i][j]))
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
    cout << dis[x][y] << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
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
    int trips;
    cin>>trips;
    while(trips--){
        int si,sj,x,y;
        cin>>si>>sj>>x>>y;
        zeroOneBfs(r, c, mp,si-1,sj-1,x-1,y-1);
    }
    
    return 0;
}