#include <bits/stdc++.h>
using namespace std;
using ll = long long;

#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))

const int mod = 1e9 + 7;

int n, k;
string s;
int moveP1[1001];
int dp[1001][1001][4];       // prev: 0 (none), 1 (P), 2 (R), 3 (S)
int back[1001][1001][4];     // stores encoded move info

bool wins(int you, int opponent) {
    return (you == 1 && opponent == 2) || // P beats R
           (you == 2 && opponent == 3) || // R beats S
           (you == 3 && opponent == 1);   // S beats P
}

// 1 = P, 2 = R, 3 = S
int rec(int level, int k, int prev) {
    if (k < 0) return -1e9;
    if (level == n) return 0;
    if (dp[level][k][prev] != -1) return dp[level][k][prev];

    int ans = -1e9;

    for (int curr = 1; curr <= 3; curr++) {
        bool changed = (prev != 0 && curr != prev);
        int k_left = k - changed;

        int win = wins(curr, moveP1[level]) ? 1 : 0;
        int val = win + rec(level + 1, k_left, curr);

        if (val > ans) {
            ans = val;
            back[level][k][prev] = curr;
        }
    }

    return dp[level][k][prev] = ans;
}

void generate(int level, int k, int prev) {
    if (level == n) return;

    int curr = back[level][k][prev];

    char moveChar = (curr == 1 ? 'P' : curr == 2 ? 'R' : 'S');
    cout << moveChar;

    bool changed = (prev != 0 && curr != prev);
    generate(level + 1, k - changed, curr);
}

void solve() {
    cin >> n >> k;
    cin >> s;

    for (int i = 0; i < n; i++) {
        if (s[i] == 'P') moveP1[i] = 1;
        else if (s[i] == 'R') moveP1[i] = 2;
        else moveP1[i] = 3;
    }

    SET(dp);
    int result = rec(0, k, 0);
    cout << result << "\n";
    generate(0, k, 0);
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int tt;
    cin >> tt;
    while (tt--) {
        solve();
    }

    return 0;
}