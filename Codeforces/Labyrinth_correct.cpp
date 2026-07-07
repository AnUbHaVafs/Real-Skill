#include <bits/stdc++.h>
using namespace std;
#define f first
#define s second
using namespace std;

class node{
    public:
    int i,j,l,r;
    node(int i,int j,int l,int r){
        this->i=i;
        this->j=j;
        this->l=l;
        this->r=r;
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,m;
    cin>>n>>m;
    int si,sj;
    cin>>si>>sj;
    int x,y;
    cin>>x>>y;
    vector<vector<char>>grid(n,vector<char>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>grid[i][j];
        }
    }

    si-=1;
    sj-=1;
    deque<node>q;
    vector<vector<bool>>vis(n,vector<bool>(m,false));
    q.push_front(node(si,sj,0,0));
    vis[si][sj]=true;
    while(!q.empty()){
        auto curr = q.front();
        q.pop_front();
        int i=curr.i;
        int j=curr.j;
        int l=curr.l;
        int r=curr.r;
        for(int di=-1;di<=1;di++){
            for(int dj=-1;dj<=1;dj++){
                if(di*di + dj*dj==1){
                    int ni=i+di;
                    int nj=j+dj;
                    if(ni>=0 && nj>=0 && ni<n && nj<m){
                        if(grid[ni][nj]!='*' && !vis[ni][nj]){
                            // top and bottom -> always push
                            // left and right -> check before pushing for limits reached or not
                            if(di==0 && dj==-1){
                                if(l+1<=x){
                                    // l+=1;
                                    q.push_back(node(ni, nj, l+1, r));
                                    vis[ni][nj] = true;
                                }   
                            }
                            else if(di==0 && dj==1){
                                if(r+1<=y){
                                    // r+=1;
                                    q.push_back(node(ni, nj, l, r+1));
                                    vis[ni][nj] = true;
                                }
                            }
                            else{
                                q.push_front(node(ni, nj, l, r));
                                vis[ni][nj] = true;
                            }
                        }
                    }
                }
            }
        }
    }

    int cntOfReachables=0;
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            if(vis[i][j])cntOfReachables++;
        }
    }
    cout<<cntOfReachables<<endl;
    return 0;
}