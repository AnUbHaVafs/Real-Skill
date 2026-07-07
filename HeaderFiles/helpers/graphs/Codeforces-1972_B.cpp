
#include <bits/stdc++.h>
using namespace std;
 
using LL = long long;
const int MX = 200005;
 
void solve() {
    int n; cin >> n;
    string s; cin >> s;
    int ans = 0;
    for (auto u : s) if (u == 'U') ans ^= 1;
    if (ans == 0) cout << "NO\n";
    else cout << "YES\n";
    return;
}
 
int main() {
#ifndef ONLINE_JUDGE
    freopen("in.txt", "r", stdin);
#endif
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin >> T;
    while (T --) {
        solve();
    }
    return 0;
}