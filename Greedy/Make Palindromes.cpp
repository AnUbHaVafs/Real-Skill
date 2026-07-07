#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> arr;

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--)
    {
        string s, ans = "";
        int i, j, n, q;
        cin >> s >> q;

        n = s.length();
        arr.clear();
        arr.resize(n);

        for (i = 0; i < n; i++)
        {
            arr[i] = vector<int>(26, 0);
            arr[i][s[i] - 'a']++;
            for (j = 0; (j < 26 && i > 0); j++)
            {
                arr[i][j] += arr[i - 1][j];
            }
        }

        while (q--)
        {
            int l, r, k, f1 = 0, f2 = 0, req = 0;
            cin >> l >> r >> k;
            l--;
            r--;
            for (i = 0; i < 26; i++)
            {
                f2 = arr[r][i];
                f1 = 0;
                if (l)
                    f1 = arr[l - 1][i];
                if ((f2 - f1) & 1)
                    req++;
            }
            req /= 2;
            if (k >= req)
                ans += '1';
            else
                ans += '0';
        }
        cout << ans << "\n";
    }

    return 0;
}
