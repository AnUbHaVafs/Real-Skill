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
const int mod = 1e9 + 7;
// string x,y;
int n ,m;
int dp[3005][3005];
// int back[3005][3005];

// int rec(int i, int j){
//     if(i==n || j==n){
//         return 0;
//     }
//     // cache check
//     if(dp[i][j]!=-1){
//         return dp[i][j];
//     }
//     int ans = 0;
//     if(nums1[i]==nums2[j]){
//         ans = max(ans, 1 + rec(i+1, j+1));
//     }
//     else{
//         ans = max(rec(i+1,j), rec(i, j+1));
//     }
//     return dp[i][j] = ans;
// }

int lengthOfLIS(vector<int> &nums)
{
    int n = nums.size();
    vector<int> lis;
    int insertedAt[n];
    for (int i = 0; i < n; i++)
    {
        if (lis.empty() || lis.back() < nums[i])
        {
            lis.push_back(nums[i]);
            insertedAt[i] = lis.size();
        }
        else
        {
            auto it = lower_bound(lis.begin(), lis.end(), nums[i]);
            *it = nums[i];
            insertedAt[i] = it - lis.begin() + 1;
        }
    }
    vector<int> final_lis;
    int currLen = lis.size();
    for (int i = n - 1; i >= 0; i--)
    {
        if (insertedAt[i] == currLen)
        {
            final_lis.push_back(nums[i]);
            currLen--;
        }
    }
    reverse(final_lis.begin(), final_lis.end());
    return lis.size();
}

void solve()
{
    cin>>n;
    vector<int> nums;
    nums.resize(n);
    for(int i=0;i<n;i++){
        cin>>nums[i];
    }
    cout<<lengthOfLIS(nums);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt=1;
    // cin >> tt;
    while (tt--)
    {
        // while(cin>>x && cin>>y){
            solve();
        // }
    }
    return 0;
}