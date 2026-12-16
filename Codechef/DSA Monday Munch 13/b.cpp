class Solution {
public:
    int widestPossibleFence(vector<int>& planks) {
        int n = planks.size();
        int maxi = 0;
        for (int i = 0; i < n; i++) {
            maxi = max(maxi, planks[i]);
        }

        vector<int> freq;
        for (int i = 0; i < n; i++) {
            freq[planks[i]]++;
        }

        vector<ll> contrib(2 * maxi + 1, 0);
        for (int v = 1; v <= maxi; v++) {
            if (freq[v] > 0) contrib[v] += freq[v];
        }
        for (int v1 = 1; v1 <= maxi; v1++) {
            if (freq[v1] == 0) continue;
            for (int v2 = v1; v2 <= maxi; v2++) {
                if (freq[v2] == 0) continue;
                int h = v1 + v2;
                ll cnt;
                if (v1 == v2) cnt = freq[v1] / 2;
                else cnt = min(freq[v1], freq[v2]);
                contrib[h] += cnt;
            }
        }

        ll ans = 0;
        for (int h = 0; h <= 2 * maxi; h++) {
            if (contrib[h] > ans) ans = contrib[h];
        }

        return ans;
    }
};