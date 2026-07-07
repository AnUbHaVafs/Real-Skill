#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define ALL(x) (x).begin(), (x).end()
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
#define mp(x, y) make_pair(x, y)
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

// (m*(m+1)/2) mod MOD
// T.C. = O(1)
ll modSumN(ll n) {
    ll x = n, y = n + 1;
    if(x % 2 == 0) x /= 2;
    else y /= 2;
    x %= MOD; y %= MOD;
    ll ans = x * y % MOD;
    if(ans < 0) ans += MOD;
    return ans;
}

// (base^exp) mod MOD
// T.C. = O(exp) X --> O(log exp)
ll modpow(ll base, ll exp) {
    ll res = 1;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

int mod = 1e9 + 7;
const int N = 100010;

int power(int a, int b, int M) {
    if(!b) return 1;
    int temp = power(a, b / 2, M);
    temp = 1LL * temp * temp % M;
    if(b % 2) temp = 1LL * temp * a % M;
    return temp;
}

int fact[N];

void pre() {
    fact[0] = 1;
    for(int i = 1; i < N; i++) {
        fact[i] = 1LL * fact[i - 1] * i % mod;
    }
}

int ncr(int n, int r) {
    if(n < r) return 0;
    assert(n >= 0 && n < N && r >= 0 && r < N);
    int ans = fact[n];
    ans = 1LL * ans * power(fact[n - r], mod - 2, mod) % mod;
    ans = 1LL * ans * power(fact[r], mod - 2, mod) % mod;
    if(ans < 0) ans += mod;
    assert(ans >= 0 && ans < mod);
    return ans;
}


void solve()
{
}

int main()
{
    IOS
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}