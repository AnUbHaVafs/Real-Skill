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
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

ll get_max_sum_subarray(vector<ll> &nums){
    ll curr_sum = 0;
    ll best_sum = -LLINF;
    for(auto v: nums){
        curr_sum+=v;
        best_sum = max(best_sum, curr_sum);
        if(curr_sum<0){
            curr_sum = 0;
        }
    }
    return best_sum;
}

int n,m;
vector<vector<int>> grid;

void solve()
{
    cin>>n>>m;
    grid.assign(n, vector<int>(m));
    for(int i=0;i<n;i++){
        for(int j=0;j<m;j++){
            cin>>grid[i][j];
        }
    }

    ll ans = -LLINF;

    if(m<=n){
        for(int l=0;l<m;l++){
            vector<ll> prefix_sum(n,0ll);
            for(int r=l; r<m; r++){
                for(int k=0; k<n; k++){
                    prefix_sum[k] += grid[k][r];
                }
                ll curr_max_sum = get_max_sum_subarray(prefix_sum);
                ans = max(ans, curr_max_sum);
            }
        }
    }
    else{
        for(int l=0;l<n;l++){
            vector<ll> prefix_sum(m,0ll);
            for(int r=l; r<n; r++){
                for(int k=0; k<m; k++){
                    prefix_sum[k] += grid[r][k];
                }
                ll curr_max_sum = get_max_sum_subarray(prefix_sum);
                ans = max(ans, curr_max_sum);
            }
        }
    }

    cout << ans << endl;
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