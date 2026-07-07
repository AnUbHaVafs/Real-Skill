#include <bits/stdc++.h>
using namespace std;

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

using ll = long long;
const ll LLINF = 1e18;
int N,M;
ll delCost,inCost;
string a,b;
ll dp[1010][1010];

ll rec1(int i, int j){
    if(i==N && j==M)return 0;
    if(j==M){
        return (N-i)*delCost;
    }
    if(i==N){
        return (M-j)*inCost;
    }

    if(dp[i][j]!=-1){
        return dp[i][j];
    }

    ll ans = LLINF;
    // match
    if(a[i]==b[j]){
        ans = min(ans, rec1(i+1,j+1));
    }
    else{
        // delete
        ans = min(ans, delCost + rec1(i+1, j));

        // insert
        ans = min(ans, inCost + rec1(i, j+1));

        // replace
        int posA = a[i]-'a'+1;
        int posB = b[j]-'a'+1;
        ans = min(ans, abs(posA-posB) + rec1(i+1,j+1));
    }

    return dp[i][j] = ans;
}

ll rec(ll D, ll I, string A, string B){
    N = A.length();
    M = B.length();
    a = A;
    b = B;
    delCost = D;
    inCost = I;
    memset(dp, -1, sizeof(dp));
    return rec1(0,0);
}

void solve()
{
    int D,I;
    cin>>D>>I;
    string A,B;
    cin>>A>>B;
    cout<<rec(D,I,A,B);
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