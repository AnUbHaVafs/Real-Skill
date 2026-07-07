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
const int MOD = 998244353;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
#define printArr(arr, n)        \
    do {                        \
        for(int i = 0; i < n; i++) \
            cout << arr[i] << " "; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}
const int MAX = 105;   // Change according to constraints

ll fact[MAX], invFact[MAX];

ll modpow(ll a, ll e) {
    ll res = 1;
    while (e) {
        if (e & 1) res = res * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return res;
}

void init_nCr() {
    fact[0] = 1;
    for (int i = 1; i < MAX; i++)
        fact[i] = fact[i - 1] * i % MOD;

    invFact[MAX - 1] = modpow(fact[MAX - 1], MOD - 2);
    for (int i = MAX - 2; i >= 0; i--)
        invFact[i] = invFact[i + 1] * (i + 1) % MOD;
}

#define NCR(n, r) ((r) < 0 || (r) > (n) ? 0LL : fact[n] * invFact[r] % MOD * invFact[(n) - (r)] % MOD)

/*
 1. Binary Array A -> calc difference array B (diff means xor, subrtact) on nieghbours
    Reducing the complex operation i, i+2 operations -> to just 11 --> 00 or  00 --> 11
 2. Convert B -> C  (alternating XOR trick C[i] = B[i]^(i mod 2)) so countign becomesr easrire now for fixied ones k and
    # of reachables arrays = (n-1)C(k) --> For array A having fixed k ones -> all others are reachables which have same k fixed ones (observation). -> ways[k] fillings
    Calculate ways[ones_count] using iterative dp on S and use the formula for fixed k ones => contr = ways[k]*(n-1Ck)
*/
/*
 Summary:
 A -> B -> C (to make operations handling easier and coutning too using combindation and dp respc.)
 Hint: Binary array + counting + operations on neighbours (diff array) + invarint among operations
 */

// dp[k][last_bit]: number of fillings till current i(we are in loop) and number of ones are k and last ending bit is last_bit (used to find next bit in C)

void solve()
{
    int n;
    cin>>n;
    int A[n];
    for(int i=0;i<n;i++){
        cin>>A[i];
    }
    vector<vector<ll>> dp(n+1, vector<ll>(2,0));
    // base case
    if(A[0]!=1)dp[0][0] = 1;
    if(A[0]!=0)dp[0][1] = 1;
    for(int i=1;i<n;i++){
        vector<vector<ll>> ndp(n+1, vector<ll>(2,0));
        vector<int> vals;
        if(A[i]==-1){
            vals = {0,1};
        }
        else{
            vals={A[i]};
        }

        for(int v:vals){
            for(int prev=0;prev<=1;prev++){
                int curr = (prev^v);
                if(i&1)
                    curr ^= 1; // curr means C[i-1] bit = s[i-1] & s[i] (S[i-1] = prev and C[i] = B[i]^(i mod 2)) and B[i] = prev^curr)
                for(int k=0;k<n;k++){
                    ndp[k+curr][v] += dp[k][prev];
                    ndp[k+curr][v] %= MOD;
                }
            }
        }
        dp = ndp;
    }

    ll ans = 0;
    for (int ones = 0; ones < n; ones++) {
        ll ways = (dp[ones][0] + dp[ones][1]) % MOD;
        ans = (ans + ways * NCR(n - 1, ones)) % MOD;
    }
    cout<<ans%MOD<<endl;
}

int main()
{
    IOS
    init_nCr();
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}