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

// if N = representation of prime factors with their exponents;
// then A[N] = sum of all exponents
// and m[n] = # of distinct primes

// Example: if N = 12 (= [2^2] * [3^1])
// then A[N] = 3, m[n] = 2;

const int maxn = 1e6+1;
int A[maxn];
int m[maxn];
int nxt[maxn]; // if we remove the copies of SPF[i] from i -> ex: nxt[12] = 3 (remove the copies of SPF which is 2) -> used to count ditinct primes
int prime[maxn]; // SPF[i]

int main()
{
    for(int p=2;p<=maxn;p++){
        if(prime[p]==0){ // if smallest prime factor is not set yet
            for(int x=p; x<=maxn; x+=p){
                // sieve marks
                prime[x] = p;
            }
        }
        if(prime[p/prime[p]]==prime[p]) nxt[p] = nxt[p/prime[p]];
        else nxt[p] = p/prime[p];
        m[p] = m[nxt[p]] + 1;
        A[p] = A[p/prime[p]] + 1;
    }

    int tt;
    cin>>tt;
    while(tt--){
        int n;
        cin>>n;
        cout<<m[n] + A[n] - 1<<endl;
    }
}