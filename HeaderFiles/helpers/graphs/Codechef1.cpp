#include <bits/stdc++.h>
using namespace std;

int main()
{
    // your code goes here
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n;
        cin >> n;
        vector<pair<int, int>> spells(n);
        for (int i = 0; i < n; i++)
        {
            int a, b;
            cin >> a >> b;
            spells[i].first=a;
            spells[i].second=b;
        }
        int ans=0;
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                ans=max(ans,spells[i].second*spells[j].first + spells[i].first*spells[j].second);
            }
        }
        cout<<ans<<endl;
    }
    return 0;
}
