#include <bits/stdc++.h>
using namespace std;

using ll = long long;
vector<ll> fact;
vector<ll> factInv;
int mod = 1e9 + 7;

ll binpow(ll a, ll b)
{
    ll ans = 1;
    while (b)
    {
        if (b % 2)
            ans = (ans * a) % mod;
        a = (a * a) % mod;
        b /= 2;
    }
    return ans;
}

ll ncr(ll n, ll r)
{
    return (((fact[n] * factInv[n - r]) % mod) * factInv[r]) % mod;
}

void solve()
{
    int n;
    cin >> n;
    vector<int> v(n);
    vector<int> pos(n, 1);
    for (int i = 0; i < n; i++)
    {
        cin >> v[i];
    }
    sort(v.begin(), v.end());

    for (int i = n - 2; i >= 0; i--)
    {
        if (v[i] == v[i + 1])
        {
            pos[i] += pos[i + 1];
        }
    }

    ll ans = binpow(2, n - 1);

    for (int i = 0; i < n; i++)
    {
        if (pos[i] == 1)
            continue;
        int temp = min(i, n - i - 1 - 1);
        for (int j = 0; j <= temp; j++)
        {
            if (j == 0)
            {
                ans = (ans + ncr(pos[i + 1], j + 1)) % mod;
                continue;
            }
            ans += (ncr(i, j) * ncr(n - 1 - i, j + 1)) % mod;
            ans %= mod;
            if (n - 1 - i - pos[i + 1] >= (j + 1))
            {
                ans -= (ncr(i, j) * ncr(n - 1 - i - pos[i + 1], j + 1)) % mod;
                ans = (ans + mod) % mod;
            }
        }
    }
    cout << ans << "\n";
}

signed main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    fact = vector<ll>(2001);
    factInv = vector<ll>(2001);
    fact[0] = 1;
    for (int i = 1; i <= 2000; i++)
    {
        fact[i] = (i * fact[i - 1]) % mod;
    }
    factInv[2000] = binpow(fact[2000], mod - 2);
    for (int i = 2000; i > 0; i--)
    {
        factInv[i - 1] = (i * factInv[i]) % mod;
    }

    int _t;
    cin >> _t;
    while (_t--)
        solve();
}
