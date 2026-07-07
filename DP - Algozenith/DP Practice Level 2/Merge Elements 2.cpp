#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
const int mod = 1e9+7;
const int inf = 1e9;

const int N = 50;
int n;
int arr[50];
int X,Y,C;
int dp[N][N][N];
int done[N][N];

// rec(l,r,mV) --> min Cost to merge arr[l...r] into a merge value of mv;
int rec(int l, int r, int mv){
    if(l==r){
        return arr[l]==mv ? 0 : inf;
    }
    if(done[l][r]){
        return dp[l][r][mv];
    }
    // for(int i=0;i<50;i++)dp[l][r][i]=1e9; 
    for(int mid=l; mid<r; mid++){
        for(int fs=0; fs<N; fs++){
            for(int ls=0; ls<N; ls++){
                int nMV = fs*X + ls*Y + C;
                dp[l][r][(nMV)%50] = min(dp[l][r][(nMV)%50], fs*ls + rec(l,mid,fs) + rec(mid+1,r,ls));
            }
        }
    }
    done[l][r] = 1;
    return dp[l][r][mv];
}

void solve()
{
    cin>>n>>X>>Y>>C;
    for(int i=0; i<n; i++)cin>>arr[i];
    // memset(dp, inf, sizeof(dp));
    for(int i=0; i<N; i++){
        for(int j=0; j<N; j++){
            for(int k=0; k<N; k++){
                dp[i][j][k] = inf;
            }
        }
    }
    CLR(done);
    int ans = inf;
    for(int i=0; i<N; i++){
        ans = min(ans, rec(0,n-1,i));
    }
    cout<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt = 1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}