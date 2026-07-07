#include <bits/stdc++.h>
using namespace std;

int main()
{
    // your code goes here
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n,k;
        cin >> n >> k;
        vector<int> v(n);
        for (int i = 0; i < n; i++){
            cin>>v[i];
        }
        int ans=0;
        if(n==1)cout<<v[0]<<endl;
        else{
            for (int i = 0; i < n; i++){
                int sum=0;
                int temp=v[i];
                v[i]=1;
                for(int j=1;j<n;j++){
                    sum+=abs(v[j]-v[j-1]);
                }
                // cout<<sum<<endl;
                ans=max(ans,sum);
                sum=0;
                v[i]=k;
                for(int j=1;j<n;j++){
                    sum+=abs(v[j]-v[j-1]);
                }
                v[i]=temp;
                // cout<<sum<<endl;
                ans=max(ans,sum);
            }
        }
        cout<<ans<<endl;
        
    }
    return 0;
}
