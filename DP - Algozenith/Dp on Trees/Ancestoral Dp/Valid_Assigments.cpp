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

int gcd(int a, int b){
    if(a==0||b==0)return a^b;
    else return gcd(b,a%b);
}

int M;
vector<int> g[10010];
int dp[100010][100];

int dfs(int node, int par, int gc){
    if(dp[node][gc]!=-1){
        return dp[node][gc];
    }
    
    int ans = 0;
    for(int col=1; col<=M; col++){
        int temp = 1;
        int cntChilds = 0;
        for(auto ch: g[node]){
            if(ch!=par){
                cntChilds++;
                temp *= dfs(ch, node, gcd(gc,col)); // total ways to fill the entire subtree would be the product of ways ofchilds
            }
        }
        if(cntChilds==0){ // base case: leaf node
            if(gcd(gc, col)==1){
                ans += 1; // valid assg.
            }
            else ans += 0; // not_valid
        }
        else{ //non-leaf node
            ans += temp; // total fill subtrees poss. for all cols till M.
        }
    }
    return dp[node][gc] = ans;
}

void solve()
{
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