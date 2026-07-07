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
// Points on Line
// # of points that lie on the same line (n<2000)
// Soln.: First we fix one point (pivot) and find all the possible slopes using another point (y2-y1/x2-x1) and the max_freq + 1 would be the ans
// but the problem here is 2 poinst on the same line can have diff slopes if they collide vs no collide means slopes could be 0/0 if they collide and
// 1/1 but they should be considered as same slope points therefore we need to mainitain same count as well and ans = max_freq + same_counts
// Also, we need to deal with -ve number so get_reduced_frac function will change
ll gcd(ll a, ll b){
    if(a==0||b==0)return a+b;
    return gcd(b,a%b);
};

pii get_reduced_frac(ll a, ll b){
    if(a==0&&b==0)return {0,0};
    if(a==0)return {0,1};
    if(b==0)return {1,0};
    int neg = 1;
    if(a<0){neg*=-1;a*=-1;}
    if(b<0){neg*=-1;b*=-1;}
    ll x = gcd(a,b);
    return {neg*(a/x),b/x};
}

void solve()
{
    int n;
    cin>>n;
    int x[n],y[n];
    for(int i=0;i<n;i++){
        cin>>x[i]>>y[i];
    }
    ll ans=0;
    for(int i=0;i<n;i++){
        map<pair<ll,ll>,ll> mp; // slopes map for pivot point i (xi,yi)
        int same = 0;
        for(int j=0;j<n;j++){
            if(x[i]!=x[j] || y[i]!=y[j]){ // means diff points
                mp[get_reduced_frac(y[i]-y[j], x[i]-x[j])]++;
            }
            else{ // same points [slope = 0/0]
                same++;
            }
        }
        for(auto v:mp){
            ans = max(ans, same+v.s);
        }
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