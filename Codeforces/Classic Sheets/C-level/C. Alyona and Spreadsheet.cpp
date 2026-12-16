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
    int n,m;
    cin>>n>>m;
    int arr[n+1][m+1];
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            cin>>arr[i][j];
        }
    }
    int last[n+1][m+1];
    for(int i=0;i<=n;i++){
        for(int j=0;j<=m;j++){
            last[i][j]=0;
        }
    }
    for(int j=1;j<=m;j++){
        for(int i=n;i>=1;i--){
            if(i==n){
                last[i][j]=n;
                continue;
            }
            if(arr[i][j]<=arr[i+1][j]){
                last[i][j] = last[i+1][j];
            }
            else last[i][j] = i;
        }
    }
    vector<int> maxLast(n+1,0);
    for(int i=1;i<=n;i++){
        for(int j=1;j<=m;j++){
            maxLast[i] = max(maxLast[i],last[i][j]);
        }
    }
    int k;
    cin>>k;
    while(k--){
        int l,r;
        cin>>l>>r;
        if(maxLast[l]>=r)cout<<"Yes"<<endl;
        else cout<<"No"<<endl;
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