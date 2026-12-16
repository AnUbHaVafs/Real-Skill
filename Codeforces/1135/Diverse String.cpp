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
#define el '\n'
#define yes cout << "YES" << el
#define no cout << "NO" << el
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

ll calcDiv(ll zeros, ll ones){
    return 1 + zeros*(zeros+1)/2 + ones*(ones+1)/2;
}

ll maxDiv(int n, int k, string str)
{
    ll zeros = count(ALL(str), '0');
    ll mini = max(0LL, zeros-k);
    ll maxi = min(1ll*n, zeros+k);
    vector<ll> divs;
    for(ll z = mini; z <= maxi; z++)
        divs.pb(calcDiv(z, n-z));
    return *max_element(ALL(divs));
}

void solve()
{
    int n,k;
    string str;
    cin>>n>>k>>str;
    cout<<maxDiv(n, k, str)<<el;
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