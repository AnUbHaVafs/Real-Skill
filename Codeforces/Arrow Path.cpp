#include<bits/stdc++.h>
using namespace std;


int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<vector<char>>grid(2,vector<char>(n));
        for(int i=0;i<n;i++)cin>>grid[0][i];
        for(int i=0;i<n;i++)cin>>grid[1][i];

       
        queue<pair<int,int>>q;
        vector<vector<bool>>vis(2,vector<bool>(n,false));

        q.push({0,0});
        vis[0][0]=true;
        bool reached = false;
        while(!q.empty()){
            auto node = q.front();
            q.pop();
            int x = node.first;
            int y = node.second;
            cout<<x<<y<<endl;

            if(y==1 && x==n-1){
                reached=true;
                cout<<"found";
                break;
            }

            bool isTopReachable = y-1>=0;
            bool isRightReachable = x+1<n;
            bool isLeftReachable = x-1>=0;
            bool isBottomReachable = y+1<2;
            // cout<<isTopReachable<<isRightReachable<<isLeftReachable<<isBottomReachable<<endl;

            if (isTopReachable)
            {
                int x1 = 0, y1 = 0;
                y1 = y - 1;
                x1 = x;

                if (grid[y1][x1] == '<')
                    x1--;
                else if (grid[y1][x1] == '>')
                    x1++;

                cout<<x1<<y1<<endl;
                if (!vis[y1][x1])
                {
                    q.push({y1, x1});
                    vis[y1][x1] = true;
                }
            }
            if (isRightReachable)
            {
                int x1 = 0, y1 = 0;
                x1 = x + 1;
                y1 = y;

                if (grid[y1][x1] == '<')
                    x1--;
                else if (grid[y1][x1] == '>')
                    x1++;

                cout << y1 << x1 << endl;
                if (!vis[y1][x1])
                {
                    q.push({y1, x1});
                    vis[y1][x1] = true;
                }
            }

            if (isLeftReachable)
            {
                int x1 = 0, y1 = 0;
                x1 = x - 1;
                y1 = y;

                if (grid[y1][x1] == '<')
                    x1--;
                else if (grid[y1][x1] == '>')
                    x1++;

                cout << x1 << y1 << endl;
                if (!vis[y1][x1])
                {
                    q.push({y1, x1});
                    vis[y1][x1] = true;
                }
            }
            if (isBottomReachable)
            {
                int x1 = 0, y1 = 0;
                y1 = y + 1;
                x1 = x;

                if (grid[y1][x1] == '<')
                    x1--;
                else if (grid[y1][x1] == '>')
                    x1++;

                cout << x1 << y1 << endl;
                if (!vis[y1][x1])
                {
                    q.push({y1, x1});
                    vis[y1][x1] = true;
                }
            }
        }
        if(reached)cout<<"Yes"<<endl;
        else cout<<"NO"<<endl;

        


    }
    return 0;
}