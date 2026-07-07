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


// SOE + primes under range [a...b]
// O(b loglogb)+ O((b−a) loglogb)

vector<int> sieve(int n)
{
    vector<int> primes;
    vector<bool> is_prime(n+1, true);
    is_prime[0] = is_prime[1] = false;

    for(int i=2; i<=n; i++) {
        if(is_prime[i]) {
            primes.push_back(i);
            for(ll j=1LL*i*i; j<=n; j+=i) {
                is_prime[j] = false;
            }
        }
    }

    return primes;
}

vector<ll> segmented_sieve(ll L, ll R) {
    // Phase 1 : use sieve to precompute primes in range [1...sqrt(R)] as base primes
    vector<int> base_primes = sieve(ceil(sqrtl(R))); // sqrtl can also be used

    // Phase 2 : sieve the range [L...R] using the primes found in range [1...sqrt(R)]
    vector<bool> is_prime(R-L+1, true);
    if(L == 1) is_prime[0] = false;

    for(auto prime:base_primes) {
        ll first_mul = ((L + prime - 1) / prime) * prime; // first mulitple of prime in range [L..R] //(L + prime - 1) / prime = Math.ceil(L/Prime)
        first_mul = max(1LL* prime * prime, first_mul); // optimization of SOE.

        while(first_mul <= R) { // can put a check here if (first_mul != prime) in case of (prime*1 == prime) which is wrong if marked. because 3*1 == 3 but 3 is prime, should not be marked
            is_prime[first_mul - L] = false;
            first_mul += prime;
        }
    }

    vector<ll> primes_l_to_r;
    for(int i=0; i<R-L+1; i++) {
        if(is_prime[i]) {
            primes_l_to_r.push_back(1LL*(i+L));
        }
    }

    return primes_l_to_r;
}


void solve()
{
    ll a,b;
    cin>>a>>b;
    vector<ll> primes = segmented_sieve(a,b);
    for(auto i: primes){
        cout<<i<<endl;
    }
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