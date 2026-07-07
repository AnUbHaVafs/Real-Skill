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

int N,M,K;
vector<ll> fac, facInv;

void generateFactorials(){
    fac.resize(N+1);
    facInv.resize(N+1);

    fac[0] = 1; fac[1] = 1;
    for(int i=2; i<=N; i++){
        fac[i] = (fac[i-1]*i)%MOD;
    }
    facInv[0] = 1; facInv[1] = 1;
    for(int i=2; i<=N; i++){
        facInv[i] = modpow(fac[i], MOD-2);
    }
}

ll nCm(int n, int m){
    ll res = 1;
    n %= MOD; m %= MOD;
    res *= fac[n];
    res *= facInv[n-m];
    res %= MOD;
    res *= facInv[m];
    res %= MOD;
    return res;
}


void solve()
{
    cin>>N>>M>>K;
    ll ans = 0;
    for(int i=0; i<=N; i++){
        ll temp = (N%2?-1:1)*(nCm(N,i));
        temp %= MOD;
        temp *= nCm((K-i*(M+1)+N-1), N-1);
        temp %= MOD;
        ans += temp;
        ans %= MOD;
    }
    cout<<ans<<endl;
}

int main()
{
    IOS
    int tt = 1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}