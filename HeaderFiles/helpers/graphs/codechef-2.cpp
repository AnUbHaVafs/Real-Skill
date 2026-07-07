#include <bits/stdc++.h>
using namespace std;

int main()
{
    long long tt;
    cin >> tt;
    while (tt--)
    {
        long long n, m;
        cin >> n >> m;
        vector<long long> batsman(n);
        for (long long i = 0; i < n; i++)
            cin >> batsman[i];
        vector<long long> bowlers(m);
        for (long long i = 0; i < m; i++)
            cin >> bowlers[i];

        // soln
        if (n + m < 11 || n < 4 || m < 4){
            cout << -1 << endl;
        }
        else
        {
            // long long ans = 0;
            sort(bowlers.begin(), bowlers.end(), greater<>());
            sort(batsman.begin(), batsman.end(), greater<>());

            // for(long long i=0;i<n;i++)cout<<batsman[i]<<" ";
            // cout<<endl;
            // for(long long i=0;i<m;i++)cout<<bowlers[i]<<" ";
            // cout<<endl;
            long long ans=0;
            for(long long i1=0;i1<=3;i1++){
                ans+=bowlers[i1];
                ans+=batsman[i1];
            }
            vector<long long>helper;
            for(long long i=4;i<n;i++)helper.push_back(batsman[i]);
            for(long long i=4;i<m;i++)helper.push_back(bowlers[i]);
            sort(helper.begin(), helper.end(), greater<>());
            for(long long i=0;i<=2;i++)ans+=helper[i];
            cout<<ans<<endl;

            // long long teamsize=8;
            // for(long long i1=0;i1<=3;i1++){
            //     ans+=bowlers[i1];
            //     ans+=batsman[i1];
            // }
            // long long i=4,j=4;
            // while(teamsize!=11){
            //     if(i==n){
            //         ans+=bowlers[j++];
            //     }
            //     else if(j==m){
            //         ans+=batsman[i++];
            //     }
            //     else{
            //         if(batsman[i]<bowlers[j])ans+=bowlers[j++];
            //         else ans+=batsman[i++];
            //     }
            //     teamsize++;
            // }
            // cout<<ans<<endl;
        }
    }
    return 0;
}

#include <bits/stdc++.h>
using namespace std;

int main()
{
    // your code goes here
    int t;
    cin >> t;
    while (t--)
    {
        int n;
        cin >> n;
        vector<int> v(n);
        for (int i = 0; i < n; i++)
            cin >> v[i];
        int foi = -1;
        vector<int> evens(n);
        for (int i = 0; i < n; i++)
        {
            if (v[i] % 2 == 0)
                evens.push_back(i);
            else if (foi == -1)
                foi = i;
        }
        int ans = 0;
        int j = -1;
        for (int i = 0; i < evens.size(); i++)
        {
            ans += (n - 1 - j);
            j = i;
        }
        if (foi != -1)
        {
            ans = max(ans, (n - 1 - foi));
        }
        cout << ans << endl;
    }
}
