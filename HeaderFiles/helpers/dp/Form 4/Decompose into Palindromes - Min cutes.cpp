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

int n;
string s;
int dp1[1001][1001];
int dp2[1001];

bool rec1(int l, int r){ // form 4
    if(l>=r)return 1;
    if(dp1[l][r]!=-1){
        return dp1[l][r];
    }
    int ans = 0;
    if(s[l-1]==s[r-1] && rec1(l+1,r-1))ans = 1;
    return dp1[l][r] = ans;
}

int rec2(int i){ // min cuts [1...i] // form 2
    if(i==0)return -1;
    if(dp2[i]!=-1){
        return dp2[i];
    }
    int ans = 1e9;
    for(int j=i-1; j>=0; j--){
        if(rec1(j+1,i)){
            ans = min(ans, 1 + rec2(j));
        }
    }
    return dp2[i] = ans;
}

void solve()
{
    cin>>n;
    cin>>s;
    SET(dp1);
    SET(dp2);
    cout<<rec2(n)<<endl;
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