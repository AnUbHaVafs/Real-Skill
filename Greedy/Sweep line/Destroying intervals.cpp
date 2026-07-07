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

using event = pair<pii,int>;

void solve()
{
    int n;
    cin>>n;
    vector<event> events;
    int l,r;
    for(int i=0;i<n;i++){
        cin>>l>>r;
        events.pb({{l,0},i});
        events.pb({{r,1},i});
    }
    bool isDeleted[n];
    memset(isDeleted, false, sizeof(isDeleted));
    sort(ALL(events));
    int ans = 0;
    multiset<int> m;
    for(auto e:events){
        if(e.f.s==0){
            m.insert(e.s);
        }
        else{
            if(isDeleted[e.s])continue;
            for(auto it: m){
                isDeleted[it] = true;
            }
            m.clear();
            ans++;
        }
    }
    cout<<ans<<endl;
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