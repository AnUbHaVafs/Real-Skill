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

// # of piars such that a[i]*j == a[j]*i
// Soln. -> a[i]/i == a[j]/j (but floating point number will cause equal to be not equals)
// thereofre we store pairs in reduced form {A[i],i} sunc that they are co-primes or have no common factors
// by removing the common divisiors from them using their gcd.

ll gcd(ll a, ll b){
    if(a==0||b==0)return a+b;
    return gcd(b,a%b);
};

pii get_reduced_frac(ll a, ll b){
    if(a==0&&b==0)return {0,0};
    if(a==0)return {0,1};
    if(b==0)return {1,0};
    ll x = gcd(a,b);
    return {a/x,b/x};
}

void solve()
{
    int n;
    cin>>n;
    int arr[n];
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    map<pair<ll,ll>,ll> mp;
    ll ans=0;
    for(int i=0;i<n;i++){
        ans += mp[get_reduced_frac(arr[i],i)];
        mp[get_reduced_frac(arr[i],i)]++;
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