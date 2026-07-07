#include <bits/stdc++.h>
using namespace std;

#define int int64_t
#define pb push_back
#define pii pair<int, int>
#define st first
#define nd second
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()

int32_t main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--)
    {
        int n, m;
        cin >> n >> m;
        int cnt = 0;
        for (int b = 1; b <= m; b++)
        {
            for (int a = b; a <= n; a += b)
            {
                if ((a + b) % (b * __gcd(a, b)) == 0)
                {
                    cnt++;
                }
            }
        }
        cout << cnt << "\n";
    }
}
