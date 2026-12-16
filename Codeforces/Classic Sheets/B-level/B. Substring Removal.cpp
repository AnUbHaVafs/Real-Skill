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

void solve()
{
    ll n;
    cin>>n;
    string s;
    cin>>s;
    bool all_same = true;
    for(ll i=0;i<n-1;i++){
        if(s[i]!=s[i+1])all_same=false;
    }
    if(all_same){
        ll ans = n*(n+1);
        ans/=2;
        cout<<ans<<endl;
    }
    else{
        ll ans = 0;
        int l=0,r=n-1;
        while(l+1<n && s[l]==s[l+1])l++;
        while(r-1>=0 && s[r]==s[r-1])r--;
        ll z1=1ll*l+1,z2=n-1ll*r;
        // cout<<z1<<" "<<z2<<endl;
        if(s[l]!=s[r]){
            ans += (z1+z2);
            ans += (z1!=0 && z2!=0) ? 1 : 0;
        }
        else{
            ans += (z1*z2);
            ans += (z1+z2);
            ans += (r - l > 1 ? 1 : 0);
        }
        cout<<ans<<endl;
    }

}

int main()
{
    IOS
    int tt=1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}