#include<bits/stdc++.h>
using namespace std;

int main(){
    int tt;
    cin>>tt;
    while(tt--){
        int n,k;
        cin>>n>>k;
        vector<int>v(n);
        for(int i=0;i<n;i++)cin>>v[i];
        
        // soln
        int max_freq=0;
        unordered_map<int,int>freq;
        for(int i=0;i<n;i++){
            freq[v[i]]++;
            max_freq=max(max_freq,freq[v[i]]);
        }

        if(max_freq>=k)cout<<k-1<<endl;
        else cout<<n<<endl;
    }
}