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

int n,k;
int arr[201];
// int dp[201];

// int rec(int stones){
//     // base case
//     if(stones==0){
//         return 0;
//     }
//     // cache check
//     if(dp[stones]!=-1){
//         return dp[stones];
//     }
//     // compute and transition
//     int ans = 0;
//     for(int i=0; i<n; i++){
//         if(arr[i]<=stones && rec(stones-arr[i])==0){
//             ans = 1;
//             break;
//         }
//     }
//     // save and return
//     return dp[stones] = ans;
// }

void solve() {
    cin >> n >> k;
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    vector<int> dp(k + 1, 0); // dp[i] = 1 if winning position, 0 otherwise

    for (int stones = 1; stones <= k; stones++) {
        for (int i = 0; i < n; i++) {
            if (arr[i] <= stones && dp[stones - arr[i]] == 0) {
                dp[stones] = 1;
                break;
            }
        }
    }

    if (dp[k]) {
        cout << "First" << endl;
    } else {
        cout << "Second" << endl;
    }
}


int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt=1;
    // cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}