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

int n,k;
int arr[10100];
int dp[10100];

// sliding window
struct monotone_deque{
    deque<ll> mn, mx;

    void insert(ll x){
        while(!mn.empty() && mn.back() > x) mn.pop_back();
        mn.push_back(x);

        while(!mx.empty() && mx.back() < x) mx.pop_back();
        mx.push_back(x);
    }

    void erase(ll x){
        if(!mn.empty() && mn.front() == x) mn.pop_front();
        if(!mx.empty() && mx.front() == x) mx.pop_front();
    }

    ll getMin(){ return mn.front(); }
    ll getMax(){ return mx.front(); }
};

void solve()
{
    cin>>n>>k;
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    monotone_deque mt;
    dp[0]=arr[0];
    for(int i=1;i<n;i++){
        mt.insert(dp[i-1]);
        if(i-k-1>=0)mt.erase(dp[i-k-1]);
        dp[i] = mt.getMin() + arr[i];
    }
    cout<<dp[n-1]<<endl;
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