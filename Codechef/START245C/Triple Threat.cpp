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
    int n,x;
    cin>>n>>x;
    string ans = "";
    if(x<=n){
        for(int i=1;i<=3*n;i++){
            if(i<=(3*n-x)){
                string s(1, '0');
                ans += s;
            }
            else{
                string s(1, '1');
                ans += s;
            }
            
        }
    }
    else{
        bool arr[n][n];
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                arr[i][j] = (i==n-1) ? 1 : 0;
            }
        }
        x -= n;
        bool flag = false;
        for(int j=n-1;j>=0;j--){
            if(flag)break;
            for(int i=0;i<n-1;i++){
                arr[i][j] = (x>0) ? 1 : 0;
                x--;
                if(x==0){
                    flag = true;
                    break;
                }
            }
        }
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                string s1(1,'1');
                string s2(1,'0');
                ans += (arr[i][j] ? s1 : s2);
            }
        }
    }
    cout<<ans<<endl;
}

int main()
{
    IOS
    int tt ;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}