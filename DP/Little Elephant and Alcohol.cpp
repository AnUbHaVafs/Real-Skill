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
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;

// TLE -> N*N*(3*N);
// pending_change -> try every submask in window of size k in rec.

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

void printBits(int mask, int totalBits = 32)
{
    for (int i = totalBits - 1; i >= 0; --i)
    {
        cout << ((mask >> i) & 1);
    }
    cout << endl;
}


const int MAXN = 17;

int n,k,m;
int arr[MAXN];
int dp[MAXN][(1<<MAXN)];

int rec(int level, int mask){
    // cout<<level<<" ";
    // printBits(mask, n);
    if(level+(k-1)==n){
        return __builtin_popcount(mask);
    }
    if(dp[level][mask]!=-1){
        return dp[level][mask];
    }

    int ans = 1e9;
    int maxVal = 0, cnt = 0;
    for(int i=level; i<level+k; i++){
        int curr = arr[i];
        int j = n-1-i;
        if((mask & (1<<j))!=0){
            curr+=1;
        }
        if(curr>maxVal){
            maxVal = curr;
            cnt = 1;
        }
        else if(curr==maxVal){
            cnt++;
        }
        // cout<<maxVal<<"-"<<cnt<<", ";
    }
    // cout<<endl;
    // cout<<maxVal<<" "<<cnt<<endl;
    // cout<<"---"<<endl;

    // don't_change
    if(cnt<m){
        ans = min(ans, rec(level+1, mask));
    }

    // change(level->level+k-1, for 0s)
    for(int i=level; i<level+k; i++){
        int curr = arr[i];
        int j = n-1-i;
        if(curr==maxVal && ((mask & (1<<j))==0)){
            if(m>1){
                ans = min(ans, rec(level+1, (mask | (1<<j))));
            }
        }
    }
    return dp[level][mask] = ans;
}

void solve()
{
    cin>>n>>k>>m;
    for(int i=0; i<n; i++){
        cin>>arr[i];
    }
    SET(dp);
    int ans = rec(0,0);
    if(ans==1e9){
        cout<<-1<<endl;
    }
    else{
        cout<<ans<<endl;
    }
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