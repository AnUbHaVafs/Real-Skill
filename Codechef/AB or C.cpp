#include <bits/stdc++.h>
using namespace std;

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);

    int t;
    cin >> t;

    while (t--)
    {
        int n;
        cin >> n;

        vector<int> A(n), B(n), C(n);

        for (int i = 0; i < n; i++)
        {
            cin >> A[i] >> B[i] >> C[i];
        }

        vector<pair<int, int>> all;

        for (int i = 0; i < n; i++)
        {
            all.push_back({A[i], i});
            all.push_back({B[i], i});
            all.push_back({C[i], i});
        }

        sort(all.begin(), all.end());

        vector<int> cnt(n, 0);
        int covered = 0;

        int l = 0;
        int ans = INT_MAX;

        for (int r = 0; r < (int)all.size(); r++)
        {
            int idx = all[r].second;

            if (cnt[idx] == 0)
                covered++;
            cnt[idx]++;

            while (covered == n)
            {
                ans = min(ans, all[r].first - all[l].first);

                int left_idx = all[l].second;
                cnt[left_idx]--;

                if (cnt[left_idx] == 0)
                    covered--;
                l++;
            }
        }

        cout << ans << "\n";
    }

    return 0;
}