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
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

const int N = 100100;
int arr[N];
int n, k;

bool check(ll mid){
    int cnt = 1;
    ll t_left = mid;
    for(int i=0; i<n; i++){
        if(t_left-arr[i]<0){
            t_left = mid;
            cnt++;
        }
        t_left -= arr[i];
    }
    return cnt<=k;
}

void solve()
{
    cin>>n>>k;
    ll mx = -INF, sum = 0; 
    for(int i=0; i<n; i++){
        cin>>arr[i];
        mx = max(mx, 1LL*arr[i]);
        sum += arr[i];
    }

    ll lo = mx,  hi = sum, ans = -1;
    while(lo<=hi){
        ll mid = lo + (hi-lo)/2;
        if(check(mid)==1){
            ans = mid;
            hi = mid-1;
        }
        else lo = mid+1;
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