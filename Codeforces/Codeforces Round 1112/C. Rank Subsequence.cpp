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
const int N=5001;
int l[N], r[N], u[N], v[N];
int n;

bool check(int m){
    int j=1;

    for(int i=1; i<=n && j<=m; i++){
        int x = m-j+1;
        if((j<l[i] || j>r[i]) && (x<u[i] || x>v[i]))j++;
    }
    return j==m+1;
}

void solve()
{
    cin>>n;
    for(int i=1;i<=n;i++){
        cin>>l[i]>>r[i]>>u[i]>>v[i];
    }
    // enumerate over all possibles lens
    for(int m=n;m>=1;m--){
        if(!check(m))continue;
        cout<<m<<endl;
        return;
    }
    cout<<0<<endl;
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