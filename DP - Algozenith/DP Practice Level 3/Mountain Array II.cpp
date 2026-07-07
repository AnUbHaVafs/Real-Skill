#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
const int mod = 1e9+7;
const int inf = 1e9;

void solve()
{
    int n;
    cin>>n;
    vector<int>nums(n);
    for(int i=0; i<n; i++)cin>>nums[i];
    vector<int> dp1(n), dp2(n), lis, lds;;
    int ans = 0;
    for(int i=0; i<n; i++){
        if(lis.empty() || lis.back()<nums[i]){
            lis.push_back(nums[i]);
            dp1[i] = lis.size();
        }
        else{
            auto it = lower_bound(lis.begin(), lis.end(), nums[i]);
            *it = nums[i];
            dp1[i] = it - lis.begin() + 1;
        }
    }
    for(int i=n-1; i>=0; i--){
        if(lds.empty() || lds.back()<nums[i]){
            lds.push_back(nums[i]);
            dp2[i] = lds.size();
        }
        else{
            auto it = lower_bound(lds.begin(), lds.end(), nums[i]);
            *it = nums[i];
            dp2[i] = it - lds.begin() + 1;
        }
        if(dp1[i]>=2 && dp2[i]>=2)ans = max(ans, dp1[i] + dp2[i] - 1);
    }
    if(ans==0){
        cout<<-1<<endl;
    }
    else{
        cout<<n-ans<<endl;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}