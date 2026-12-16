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

struct state{
    bool isDeletable;
    pii lmax, rmax;

    void init(){
        isDeletable = false;
        lmax = {-1,-1};
        rmax = {-1,-1};
    }
};

state dp[2010][2010];
int arr[2010];

state rec(int l, int r){
    if(abs(l-r)<=2){
        int len = abs(l-r);
        state sbase;
        sbase.init();
        sbase.isDeletable = true;
        if(len==1){
            sbase.lmax.f = arr[l];
            sbase.rmax.s = arr[l];
        }
        else{
            sbase.lmax = {arr[l],arr[r]};
            sbase.rmax = {arr[l],arr[r]};
        }
    }

    // transitions
    // for(int )
}

void solve()
{
    int n;
    cin>>n;
    int arr[n];
    for(int i=0;i<n;i++)cin>>arr[i];
    for(int i=0;i<n;i++){
        for(int j=i;j<n;j++){
            if(j-i>=1){
                state s;
                s.init();
                dp[i][j] = s;
            }
        }
    }
    rec(0,n-1);
    int ans = 0;
    for(int i=0;i<n;i++){
        for(int j=i;j<n;j++){
            if(j-i>=1){
                state curr = dp[i][j];
                if(curr.isDeletable){
                    ans++;
                }
            }
        }
    }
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