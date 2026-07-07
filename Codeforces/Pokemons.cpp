#include<bits/stdc++.h>
using namespace std;

int main(){
    int tt;
    cin>>tt;
    while(tt--){
        int n,x,y;
        cin>>n>>x>>y;
        vector<int>pokemons(n);
        for(int i=0;i<n;i++)cin>>pokemons[i];
        int ans=0;
        for(int i=0;i<n;i++)ans+=min(pokemons[i]*x,y);
        cout<<ans<<endl;
    }
    return 0;
}