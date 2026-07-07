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

int n;
ll nums[100001];

void solve()
{
    cin>>n;
    for(int i=0 ;i<n; i++){
        cin>>nums[i];
    }
    ll ans = LLONG_MIN, mx = (ll)1, mn = (ll)1;
    for(int  i=0; i<n; i++){
        ll t = mn;
        mn = min(nums[i], min(mn*nums[i], mx*nums[i]));
        mx = max(nums[i], max(t*nums[i], mx*nums[i]));
        ans = max(ans, mx);
    }
    cout<<ans<<endl;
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