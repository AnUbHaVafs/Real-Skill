#include<bits/stdc++.h>
using namespace std;

int main(){
    int n,m;
    cin>>n>>m;
    vector<vector<int>>fights(m,vector<int>(3));
    for(int i=0;i<m;i++){
        int l,r,w;
        cin>>l>>r>>w;
        fights[i][0]=l;
        fights[i][1]=r;
        fights[i][2]=w;
    }
    vector<int>conquerors(n,-1);
    for(auto it:fights){
        for(int j=it[0];j<=it[1];j++){
            if(j==it[2])continue;
            if(conquerors[j-1]==-1)conquerors[j-1]=it[2];
        }
    }
    for(int i=0;i<n;i++){
        if(conquerors[i]==-1)cout<<0<<" ";
        else cout<<conquerors[i]<<" ";
    }
    return 0;
}