#include <iostream>
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define N 1005
#define M 1000000009
#define pi pair<int, int>
#define F first
#define S second
#define pb push_back
#define ld long double
#define inf 200000000009
#define pii pair<pi, pi>
//||

//"\n"
string s[N];
int n, m, k;
int vis[N][N][4], d[N][N][4], vis2[N][N][4];
int dx[] = {1, 0, -1, 0};
int dy[] = {0, 1, 0, -1};
int check(int x, int y)
{
    if (x < 0 || y < 0 || x >= n || y >= m || s[x][y] == '#')
        return 0;
    return 1;
}
void bfs(int x, int y)
{
    int j;
    deque<pii> q; // x,y,dir,dist(k waala)
    q.push_front({{x, y}, {0, 0}});
    q.push_front({{x, y}, {1, 0}});
    q.push_front({{x, y}, {2, 0}});
    q.push_front({{x, y}, {3, 0}});

    d[x][y][0] = 1;
    d[x][y][1] = 1;
    d[x][y][2] = 1;
    d[x][y][3] = 1;

    vis[x][y][0] = 1;
    vis[x][y][1] = 1;
    vis[x][y][2] = 1;
    vis[x][y][3] = 1;

    while (!q.empty())
    {
        pii x = q.front();

        int x1 = x.F.F;
        int y1 = x.F.S;
        int d1 = x.S.F;
        int dist = x.S.S;

        q.pop_front();

        if (vis2[x1][y1][d1])
            continue;
        vis2[x1][y1][d1] = 1;

        for (j = 0; j < 4; j++)
        {
            if (check(x1 + dx[j], y1 + dy[j]))
            {
                // cout<<x1+dx[j]<<" "<<y1+dy[j]<<endl;

                // 0-edge weight // If I moved in the same direction from {x1,y1,di} to {ni,nj,j} (iska matlb ->
                // {x1,y1} jis direction se reach hua tha I have moved in same dirn so 0-edge case (ofc, dist<k))
                // visualization:
                // --> Node(0) ---> Node(1) (0-edge case)
                // (j)          (d1)
                if (j == d1 && dist < k && d[x1 + dx[j]][y1 + dy[j]][j] > d[x1][y1][d1])
                {
                    q.push_front({{x1 + dx[j], y1 + dy[j]}, {j, dist + 1}});
                    d[x1 + dx[j]][y1 + dy[j]][j] = min(d[x1 + dx[j]][y1 + dy[j]][j], d[x1][y1][d1]);
                    vis[x1 + dx[j]][y1 + dy[j]][j] = 1;
                }
                // 1-edge weight case (I have moved in the different direction in which previous node was visited)
                // visualization:
                // --> Node(0) -
                // (j)         |
                //             |
                //             | (d1)
                //           Node(1) (1-edge case)
                else if (d[x1 + dx[j]][y1 + dy[j]][j] > d[x1][y1][d1] + 1)
                {
                    q.push_back({{x1 + dx[j], y1 + dy[j]}, {j, 1}});

                    d[x1 + dx[j]][y1 + dy[j]][j] = min(d[x1 + dx[j]][y1 + dy[j]][j], d[x1][y1][d1] + 1);
                    vis[x1 + dx[j]][y1 + dy[j]][j] = 1;
                }
            }
        }
    }
}

main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int i, ans = (int)1e9, j;
    cin >> n >> m >> k;

    for (i = 0; i < n; i++)
        cin >> s[i];
    int x1, y1, x2, y2;
    cin >> x1 >> y1 >> x2 >> y2;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            for (int gg = 0; gg < 4; gg++)
                d[i][j][gg] = (int)1e9;

    x1--;
    y1--;
    x2--;
    y2--;
    bfs(x1, y1);
    if (x1 == x2 && y1 == y2)
    {
        cout << 0 << endl;
        return 0;
    }

    // cout<<d[0][2][1]<<endl;
    for (j = 0; j < 4; j++)
        ans = min(ans, d[x2][y2][j]);
    if (ans == (int)1e9)
        cout << -1;
    else
        cout << ans;

    return 0;
}
// // TC= O(n+m)

// #include <bits/stdc++.h>
// using namespace std;

// class Node{
//     public:
//     int x,y,steps;
//     char dirn;
//     int secs;
//     Node(int x,int y,int steps,int dirn){
//         this->x=x;
//         this->y=y;
//         this->steps=steps;
//         this->dirn=dirn;
//         // this->secs=secs;
//     }
// };

// char findDirn(int di, int dj)
// {
//     if (di == -1)
//         return 't';
//     else if (di == 0 && dj == -1)
//         return 'l';
//     else if (di == 0 && dj == 1)
//         return 'r';
//     return 'b';
// }

// int main()
// {
//     ios::sync_with_stdio(false);
//     cin.tie(0);
//     int n, m, k;
//     cin >> n >> m >> k;
//     vector<vector<char>> room(n, vector<char>(m));
//     for (int i = 0; i < n; i++)
//     {
//         for (int j = 0; j < m; j++)
//         {
//             cin >> room[i][j];
//         }
//     }
//     int si, sj, desti, destj;
//     cin >> si >> sj >> desti >> destj;
//     si -= 1;
//     sj -= 1;
//     desti -= 1;
//     destj -= 1;
//     // solution
//     deque<Node> q;
//     vector<vector<int>> Secs(n, vector<int>(m, n*m));
//     q.push_front({si, sj, 0, 'r'});
//     Secs[si][sj] = 0;
//     while (!q.empty())
//     {
//         auto currCell = q.front();
//         q.pop_front();
//         int i = currCell.x;
//         int j = currCell.y;
//         int steps = currCell.steps;
//         char dirn = currCell.dirn;
//         // cout<<"dirn: "<<i<<j<<endl;
//         for (int di = -1; di <= 1; di++)
//         {
//             for (int dj = -1; dj <= 1; dj++)
//             {
//                 if (di * di + dj * dj == 1)
//                 {
//                     char newDirn = findDirn(di, dj);

//                     // Cases->
//                     // If I'm moving in same dirn. 
//                        // if allowed (in range) && valid (empty)
//                           // increase steps
//                        // if not allowed(exceeding range) && valid  
//                           // increase no of seconds
//                     // else 
//                         // increase no. of secs and change dirn. accordingly
//                     int ni = i + di;
//                     int nj = j + dj;
//                     if (ni >= 0 && nj >= 0 && ni < n && nj < m){
//                         if (newDirn == dirn)
//                         {
//                             bool allowed = steps < k;
//                             bool valid = room[ni][nj] == '.';
//                             if(allowed && valid){
//                                 int originialSecsToNeig = Secs[ni][nj];
//                                 int calculatedSecsToNeig = (steps==0)?Secs[i][j]+1:Secs[i][j];
//                                 if (originialSecsToNeig > calculatedSecsToNeig)
//                                 {
//                                     Secs[ni][nj] = calculatedSecsToNeig;
//                                     q.push_front({ni, nj,steps+1,dirn});
//                                 }
//                             }
//                             else if(!allowed && valid){
//                                 int originialSecsToNeig = Secs[ni][nj];
//                                 int calculatedSecsToNeig = (steps == k) ? Secs[i][j] + 1 : Secs[i][j];
//                                 steps=1;
//                                 if (originialSecsToNeig > calculatedSecsToNeig)
//                                 {
//                                     Secs[ni][nj] = calculatedSecsToNeig;
//                                     q.push_front({ni, nj, 1, dirn});
//                                 }
//                             }
//                         }
//                         else{
//                             bool valid = room[ni][nj] == '.';
//                             if(valid){
//                                 int originialSecsToNeig = Secs[ni][nj];
//                                 int calculatedSecsToNeig = Secs[i][j] + 1;
//                                 if (originialSecsToNeig > calculatedSecsToNeig)
//                                 {
//                                     Secs[ni][nj] = calculatedSecsToNeig;
//                                     q.push_back({ni, nj, 1, newDirn});
//                                 }
//                             }
//                         }
//                     }
//                 }
//             }
//         }
//     }
//     (Secs[desti][destj] == n*m) ? cout << "-1" : cout << Secs[desti][destj];
//     return 0;
// }

// TLE -> O(n+m)*k

// #include<bits/stdc++.h>
// using namespace std;

// char findDirn(int di, int dj){
//     if(di==-1)return 't';
//     else if(di==0 && dj==-1)return 'l';
//     else if(di==0 && dj==1)return 'r';
//     return 'b';
// }

// int main(){
//     ios::sync_with_stdio(false);
//     cin.tie(0);
//     int n, m ,k;
//     cin>>n>>m>>k;
//     vector<vector<char>>room(n,vector<char>(m));
//     for(int i=0;i<n;i++){
//         for(int j=0;j<m;j++){
//             cin>>room[i][j];
//         }
//     }
//     int si,sj,desti,destj;
//     cin>>si>>sj>>desti>>destj;
//     si-=1;
//     sj-=1;
//     desti-=1;
//     destj-=1;
//     // solution
//     queue<pair<int,int>>q;
//     vector<vector<int>>dist(n,vector<int>(m,INT_MAX));
//     q.push({si,sj});
//     dist[si][sj]=0;
//     while(!q.empty()){
//         auto currCell = q.front();
//         q.pop();
//         int i=currCell.first;
//         int j=currCell.second;
//         // cout<<"dirn: "<<i<<j<<endl;
//         for(int di=-1;di<=1;di++){
//             for(int dj=-1;dj<=1;dj++){
//                 if(di*di + dj*dj == 1){
//                     bool valid=true;
//                     char dirn = findDirn(di, dj);
//                     for(int range=0;range<k;range++){
//                         int ni=i+di;
//                         int nj=j+dj;
//                         if(dirn=='l')nj-=range;
//                         if(dirn=='r')nj+=range;
//                         if(dirn=='t')ni-=range;
//                         if(dirn=='b')ni+=range;

//                         if(ni>=0 && nj>=0 && ni<n && nj<m){
//                             // cout<<ni<<nj<<endl;
//                             if(room[ni][nj]=='#'){
//                                 valid=false;
//                                 break;
//                             }
//                             else{
//                                 //relaxation of nodes
//                                 int originialDistToNeig = dist[ni][nj];
//                                 int calculatedDistToNeig = dist[i][j]+1;
//                                 if (originialDistToNeig > calculatedDistToNeig){
//                                     originialDistToNeig = calculatedDistToNeig;
//                                     dist[ni][nj]=calculatedDistToNeig;
//                                     q.push({ni,nj});
//                                 }
//                             }
//                         }
//                         // if(!valid)break;
//                     }
//                 }
//             }
//         }
//     }
//     (dist[desti][destj] == INT_MAX) ? cout << "-1" : cout << dist[desti][destj];
//     return 0;
// }