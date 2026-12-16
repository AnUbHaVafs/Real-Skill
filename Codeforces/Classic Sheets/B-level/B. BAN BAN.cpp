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

string s = "BAN";

void solve()
{
    int n;
    cin>>n;
    string st;
    for(int i=0;i<n;i++){
        st+=s;
    }
    
    vector<int> occurrN, occurrA;
    int i=1,j=2;
    while(i<3*n && j<3*n){
        occurrA.pb(i);
        occurrN.pb(j);
        i+=3;j+=3;
    }
    int nn = occurrA.size();
    int l=0,r=nn-1;
    int ans=0;
    vector<pii>res;
    while(l<=r){
        if(occurrA[l]<occurrN[r]){
            ans++;
            res.pb({occurrA[l] + 1, occurrN[r] + 1});
        }
        l++,r--;
    }
    cout<<ans<<endl;
    for(auto v:res){
        cout<<v.f<<" "<<v.s<<endl;
    }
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