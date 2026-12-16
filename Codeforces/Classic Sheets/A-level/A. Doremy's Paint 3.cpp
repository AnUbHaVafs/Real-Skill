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
    int n;
    cin>>n;
    int a[n];
    int x1=-1,x2=-1,c1=0,c2=0;
    bool ans = 1;
    for(int i=0;i<n;i++){
        cin>>a[i];
        if(x1==-1 || x1==a[i]) {
            if(x1==-1)x1=a[i];
            c1++;
        }
        else if(x2==-1 || x2==a[i]){
            if(x2==-1)x2=a[i];
            c2++;
        }
        else{
            ans=false;
        }
    }
    if(!ans){
        cout << "NO" << endl;
        return;
    }
    if(abs(c1-c2)<=1 || c1==0 || c2==0)cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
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