#include <bits/stdc++.h>
using namespace std;

using int64 = long long;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int N, K;
        cin >> N >> K;

        vector<int64> A(N), C(N);
        for (int i = 0; i < N; i++) cin >> A[i];
        for (int i = 0; i < N; i++) cin >> C[i];

        vector<int64> vals = A;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());

        int64 ans = 0;

        for (int64 x : vals) {
            vector<pair<int64,int>> up, down;

            for (int i = 0; i < N; i++) {
                if (A[i] >= x)
                    up.push_back({0, i});
                else
                    up.push_back({(x - A[i]) * C[i], i});
            }

            sort(up.begin(), up.end());

            int64 costTop = 0;
            vector<int> chosen(N, 0);

            for (int i = 0; i < K; i++) {
                costTop += up[i].first;
                chosen[up[i].second] = 1;
            }

            int64 extra = (1LL<<60);

            for (int i = 0; i < N; i++) {
                if (!chosen[i]) {
                    if (A[i] >= x)
                        extra = 0;
                    else
                        extra = min(extra, (x - A[i]) * C[i]);
                }
            }

            if (extra == (1LL<<60)) continue;

            int64 profit = 1LL * K * x - costTop - extra;
            ans = max(ans, profit);
        }

        cout << ans << "\n";
    }

    return 0;
}