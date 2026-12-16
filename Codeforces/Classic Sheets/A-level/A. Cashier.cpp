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

void solve()
{
    int n,L,a;
    cin>>n>>L>>a;
    vector<pii> v(n);
    for(int i=0;i<n;i++){
        cin>>v[i].f>>v[i].s;
    }
    int ans = 0;
    for(int i=0;i<n;i++){
        if(v[i].f==0)continue;
        int r = v[i].f-1;
        int l = i ? (v[i-1].f + v[i-1].s) : 0;
        if(l<=r){
            ans += (r-l+1)/a;
        }
    }
    ans += (L-(n ? v[n-1].f+v[n-1].s : 0))/a;
    cout<<ans<<endl;
}

int main()
{
    IOS
    int tt=1;
    // cin >> tst;  
    while (tt--)
    {
        solve();
    }
    return 0;
}