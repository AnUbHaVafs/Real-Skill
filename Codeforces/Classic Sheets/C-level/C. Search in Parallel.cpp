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


vector<int> r;

bool comp(const int &col1, const int &col2){
    return r[col1-1] > r[col2-1];
}

void CLEAR(){
    r.clear();
}

void solve()
{
    int n,s1,s2;
    cin>>n>>s1>>s2;
    r.resize(n);
    for(int i=0;i<n;i++)cin>>r[i];
    vector<int> idx;
    for(int i=1;i<=n;i++)idx.pb(i);
    sort(ALL(idx), comp);

    int a = s1, b = s2;
    vector<int> al,bl;
    for(auto x:idx){
        if(a<=b){
            al.pb(x);
            a+=s1;
        }
        else{
            bl.pb(x);
            b+=s2;
        }
    }
    cout<<al.size()<<" ";
    for(auto xa:al)cout<<xa<<" ";
    cout<<endl;
    cout<<bl.size()<<" ";
    for(auto xb:bl)cout<<xb<<" ";
    cout<<endl;
    CLEAR();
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