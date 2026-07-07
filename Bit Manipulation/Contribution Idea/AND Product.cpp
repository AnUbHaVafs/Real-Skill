#include <bits/stdc++.h>
using namespace std;
using ll = long;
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

// cnt of 1's till x [0...x]
ll get_and_product(ll x, ll y){
    ll ans1 = 0;
    ll ans2 = 0;
    ll finalAns = 0;
    ll tot1 = x+1;
    ll tot2 = y+1;
    for(int i=0; i<60; i++){
        ll full1 = (tot1/(1LL<<(i+1)));
        ll left1 = tot1%(1LL<<(i+1));
        ll extra1 = max(left1-(1LL<<i), 0LL);
        ans1 = full1*(1LL<<i) + extra1;

        ll full2 = (tot2/(1LL<<(i+1)));
        ll left2 = tot2%(1LL<<(i+1));
        ll extra2 = max(left2-(1LL<<i), 0LL);
        ans2 = full2*(1LL<<i) + extra2;

        if(ans2-ans1==y-x){
            finalAns |= (1ll<<i);
        }
    }
    return finalAns;
}


void solve()
{
    int n;
    cin>>n;
    while(n--){
        ll a,b;
        cin>>a>>b;
        if(!a || !b){
            cout<<0<<endl;
            return;
        }
        ll ans  = get_and_product(a-1,b); // build ans from - {# of 1's [0...b] - # of 1's [0...a-1]}
        cout<<ans<<endl;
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