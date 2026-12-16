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
int n,x,y;
vector<int> a;

void setMin(int &mn1, int &mn2, int &val){
    if(val<mn1){
        mn2=mn1;
        mn1=val;
    }
    else if(val<mn2){
        mn2 = val;
    }
}

void solve()
{
    // cin>>n>>x>>y;
    // for(int &z: a)cin>>z;
    // int k=0;
    // int mn1 = INF, mn2 = INF;
    // while(k!=y){
    //     setMin(mn1,mn2,a[k]);
    //     k++;
    // }
    // int i=-1,j=0,k=y;
    // while(j!=n){
    //     if(a[j]==mn1){cout<<j<<endl; break;}
    //     if(i==-1){
    //         i++;
    //         if(x==0)i++;
    //     }
    //     if(j-i>=x){
    //         if(a[i]==mn1){
    //             mn1 = mn2;
    //         }
    //         else i++;
    //     }
    // }
    cin>>n>>x>>y; a.clear(); a.resize(n);
    for(int &z: a)cin>>z;
    for(int i=0;i<n;i++){
        int mn1=INF;
        for(int len=0; len<=x && i-len>=0; len++){
            mn1 = min(mn1, a[i-len]);
        }
        for(int len=0; len<=y && i+len<n; len++){
            mn1 = min(mn1, a[i+len]);
        }
        if(a[i]==mn1){cout<<i+1<<endl; return;}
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