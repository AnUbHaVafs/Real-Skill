#include <bits/stdc++.h>
using namespace std;

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        int n, k;
        cin >> n >> k;
        vector<int> dicePosn(n);
        for (int i = 0; i < n; i++)
            cin >> dicePosn[i];
        sort(dicePosn.begin(), dicePosn.end());
        int ans = 0;
        for (int i = 0; i < n; i++)
        {
            if (k > 0)
            {
                ans += max(dicePosn[i], 7 - dicePosn[i]);
                k--;
                continue;
            }
            ans += dicePosn[i];
        }
        cout << ans << endl;
    }
    return 0;
}