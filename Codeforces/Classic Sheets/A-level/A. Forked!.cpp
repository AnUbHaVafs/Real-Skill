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

int dx[4] = {-1, -1, 1, 1};
int dy[4] = {1, -1, 1, -1};

void solve()
{
    int a,b;
    cin>>a>>b;
    int kx,ky,qx,qy;
    cin>>kx>>ky;
    cin>>qx>>qy;
    set<pair<int,int>> king, queen;

    for(int i = 0; i < 4; i++) {
        king.insert({kx + dx[i] * a, ky + dy[i] * b});
        king.insert({kx + dx[i] * b, ky + dy[i] * a});
    }

    for(int i = 0; i < 4; i++) {
        queen.insert({qx + dx[i] * a, qy + dy[i] * b});
        queen.insert({qx + dx[i] * b, qy + dy[i] * a});
    }

    int ans = 0;
    for (auto p : king)
        if (queen.count(p))
            ans++;

    cout << ans << '\n';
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