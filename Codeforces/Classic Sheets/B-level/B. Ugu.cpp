// #include <bits/stdc++.h>
// using namespace std;
// using ll = long long;
// #define SET(p) memset(p, -1, sizeof(p))
// #define CLR(p) memset(p, 0, sizeof(p))
// #define pii pair<int, int>
// #define ALL(x) (x).begin(), (x).end()
// #define psi pair<string, int>
// #define pb push_back
// #define f first
// #define s second
// #define mp(x, y) make_pair(x, y)
// #define two(X) (1<<(X))
// #define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
// const int MOD = 1e9+7;
// const int INF = 1e9;
// const ll LLINF = 1e18;
// int dx[4] = {-1, 1, 0, 0};
// int dy[4] = {0, 0, -1, 1};
// int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
// int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
// #define printArr(arr, n)        \
//     do {                        \
//         for(int i = 0; i < n; i++) \
//             cout << arr[i] << " "; \
//         cout << endl;           \
//     } while(0)

// void setIO(string s)
// {
//     ios_base::sync_with_stdio(0);
//     cin.tie(0);
//     freopen((s + ".in").c_str(), "r", stdin);
//     freopen((s + ".out").c_str(), "w", stdout);
// }

// void solve()
// {
//     int n;
//     cin>>n;
//     string s;
//     cin>>s;
//     int prev=-1, ans=0;
//     for(char c:s){
//         int curr = c-'0';
//         if(prev==-1){
//             prev=curr;
//             continue;
//         }
//         if(curr==prev)continue;
//         else{
//             if(curr==0 && prev==1){
//                 ans++;                
//             }
//             prev = curr;
//         }
//     }
//     if(ans){
//         if(s[n-1]=='1') cout<<2*ans<<endl;
//         else cout<<2*ans-1<<endl;
//     }
//     else cout<<0<<endl;
// }

// int main()
// {
//     IOS
//     int tt;
//     cin >> tt;  
//     while (tt--)
//     {
//         solve();
//     }
//     return 0;
// }


#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;

    // Count the number of boundary transitions where s[i] != s[i+1]
    int transitions = 0;
    for (int i = 0; i < n - 1; ++i) {
        if (s[i] != s[i + 1]) {
            transitions++;
        }
    }

    // Apply the rule based on the first character
    if (s[0] == '0') {
        cout << max(0, transitions - 1) << "\n";
    } else {
        cout << transitions << "\n";
    }
}

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}