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

// You should think:
//         Step 1: Fix one side (usually l) - treat arr[l] independently
//         ans = 1 + rec(l+1, r);

//         Step 2: Try to merge it with future equal elements
//             for (int k = l+1; k <= r; k++) {
//                 if (arr[l] == arr[k]) {
//                     ans = min(ans,
//                         rec(l+1, k-1)   // remove middle
//                     + rec(k+1, r)     // solve remaining
//                     );
//                 }
//             }

int n;
int arr[105];
int dp[105][105];
// Interval DP with “merging after clearing middle”
// min.  no. of seconds to remove the [l..r]
int rec(int l, int r){
    if(l==r){
        return 1;
    }
    if(r<l)return 0;
    // cache check
    if(dp[l][r]!=-1){
        return dp[l][r];
    }
    // compute and tansitions
    int ans = 1e9;
    // delete 1st element as individual palindrome
    ans = min(ans, 1 + rec(l+1,r));
    // delete the immediate next element if matches
    if(arr[l]==arr[l+1]){ //just an optimization
        ans = min(ans, 1 + rec(l+2, r));
    }
    for(int k=l+2; k<=r; k++){
        if(arr[l]==arr[k]){
            ans = min(ans, rec(l+1,k-1) + rec(k+1,r));   
        }
    }
    // save and return
    return dp[l][r] = ans;
}

void solve()
{
    cin>>n;
    memset(arr, 0 , sizeof(arr));
    for(int i=1; i<=n; i++){
        cin>>arr[i];
    }
    SET(dp);
    cout<<rec(1,n)<<endl;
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