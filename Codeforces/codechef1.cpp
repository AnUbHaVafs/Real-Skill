#include <bits/stdc++.h>
using namespace std;

class Node
{
public:
    int x, y, dis;
    Node(int x1, int y1, int dis1)
    {
        x = x1;
        y = y1;
        dis = dis1;
    }
};

int main()
{
    // your code goes here
    int t;
    cin >> t;
    while (t--)
    {
        int n, m, x1, y1;
        cin >> n >> m >> x1 >> y1;

        queue<Node> q;
        q.push(Node(x1, y1, 0));
        int ans = 0;
        vector<vector<bool>>vis(n+1,vector<bool>(m+1,false));
        while (!q.empty())
        {
            auto node = q.front();
            q.pop();
            int x = node.x;
            int y = node.y;
            int dis = node.dis;
            vis[x][y]=true;
            // cout<<dis<<endl;
            ans = ans ^ dis;
            // cout<<x<<y<<dis<<endl;
            // neighbours
            if(x>=1 && x<=n && y>=1 && y<=m){
                if (x + 1 <= n && y <= m && !vis[x + 1][y])
                {
                    int manDis = abs(x1 - (x + 1)) + abs(y1 - (y));
                    q.push(Node(x + 1, y, manDis));
                    vis[x + 1][y] = true;
                }

                if (x - 1 >= 1 && y <= m && !vis[x - 1][y])
                {
                    int manDis = abs(x1 - (x - 1)) + abs(y1 - (y));
                    q.push(Node(x - 1, y, manDis));
                    vis[x - 1][y] = true;
                }
                if (x <= n && y + 1 <= m && !vis[x][y + 1])
                {
                    int manDis = abs(x1 - (x)) + abs(y1 - (y + 1));
                    q.push(Node(x, y + 1, manDis));
                    vis[x][y + 1] = true;
                }

                if (x <= n && y - 1 >= 1 && !vis[x][y - 1])
                {
                    int manDis = abs(x1 - (x)) + abs(y1 - (y - 1));
                    q.push(Node(x, y - 1, manDis));
                    vis[x][y - 1] = true;
                }
            }
                
        }
        cout << ans << endl;
        // cout<<"-------------------"<<endl;
    }
}
