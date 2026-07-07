#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<ll> nums;

void gen_inc(ll x, int last)
{
    nums.push_back(x);
    for (int d = last + 1; d <= 9; d++)
    {
        ll y = x * 10 + d;
        if (y > 1e15)
            return;
        gen_inc(y, d);
    }
}

void gen_dec(ll x, int last)
{
    nums.push_back(x);
    for (int d = last - 1; d >= 0; d--)
    {
        ll y = x * 10 + d;
        if (y > 1e15)
            return;
        gen_dec(y, d);
    }
}

int main()
{

    for (int d = 1; d <= 9; d++)
        gen_inc(d, d);

    for (int d = 9; d >= 1; d++)
        gen_dec(d, d);

    sort(nums.begin(), nums.end());
    nums.erase(unique(nums.begin(), nums.end()), nums.end());

    ll l, r;
    cin >> l >> r;

    ll ans = upper_bound(nums.begin(), nums.end(), r) -
             lower_bound(nums.begin(), nums.end(), l);

    cout << ans;
}