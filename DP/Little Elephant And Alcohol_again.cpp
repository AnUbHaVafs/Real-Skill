#include <bits/stdc++.h>
using namespace std;

int countSetBits(int mask) {
    return __builtin_popcount(mask);
}

bool isValid(const vector<int>& R, int K, int M) {
    int n = R.size();
    for (int i = 0; i <= n - K; ++i) {
        int maxVal = *max_element(R.begin() + i, R.begin() + i + K);
        int count = 0;
        for (int j = i; j < i + K; ++j) {
            if (R[j] == maxVal) count++;
        }
        if (count >= M) return false;
    }
    return true;
}

void solve() {
    int n, k, m;
    cin >> n >> k >> m;
    vector<int> arr(n);
    for (int& x : arr) cin >> x;

    int ans = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
        vector<int> temp = arr;
        for (int i = 0; i < n; ++i) {
            if ((mask >> i) & 1) temp[i]++;
        }
        if (isValid(temp, k, m)) {
            ans = min(ans, countSetBits(mask));
        }
    }
    cout << (ans == INT_MAX ? -1 : ans) << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) solve();
}
