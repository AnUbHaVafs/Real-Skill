#include<bits/stdc++.h>
using namespace std;

int main(){
    int tt;
    cin>>tt;
    while(tt--){
        int n,m;
        cin>>n>>m;
        vector<vector<char>>grid(n,vector<char>(m));
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                cin>>grid[i][j];
            }
        }

        // soln
        int bl = m - 1, br = 0, bt = n - 1, bb = 0;
        int wl = m - 1, wr = 0, wt = n - 1, wb = 0;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]=='W'){
                    wt=min(wt,i);
                    wb=max(wb,i);
                    wl=min(wl,j);
                    wr=max(wr,j);
                }
                else if (grid[i][j] == 'B')
                {
                    bt = min(bt, i);
                    bb = max(bb, i);
                    bl = min(bl, j);
                    br = max(br, j);
                }
            }
        }
        // cout<<bl<<br<<bt<<bb<<endl;
        // cout<<wl<<wr<<wt<<wb<<endl;
        vector<vector<char>>ans(n,vector<char>(m,'e'));
        // black paint
        for(int i=bt;i<=bb;i++){
            for(int j=bl;j<=br;j++){
                ans[i][j]= 'b';
            }
        }
        // white paint
        for(int i=wt;i<=wb;i++){
            for(int j=wl;j<=wr;j++){
                if(ans[i][j]=='b')ans[i][j]='a';
                else ans[i][j]='w';
            }
        }

        if(ans[0][0]==ans[n-1][m-1] || ans[0][0]=='a' || ans[n-1][m-1]=='a'){
            cout<<"yes"<<endl;
        }
        else cout<<"no"<<endl;
    }
    return 0;
}