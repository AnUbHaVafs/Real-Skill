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
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

#define fr(i,n) for(int i=0; i<(n); i++)
#define rep(i,a,b) for(int i=(a); i<=(b); i++)
#define per(i,a,b) for(int i=(a); i>=(b); i--)
const ll MLOG = 20;
const ll MAXN = (1<<MLOG);

void forward1(ll dp[]){ // adding this ele contr. to its super sets
    fr(bit,MLOG)fr(i,MAXN)if(i&(1<<bit)){dp[i]+=dp[i^(1<<bit)];}
}
void backward1(ll dp[]){ // rem this ele contr from its super set
    fr(bit, MLOG) per(i, MAXN-1, 0) if (i & (1 << bit)) { dp[i] -= dp[i ^ (1 << bit)]; }
}
void forward2(ll dp[]){ // pulling super sets contr. to this set
    fr(bit, MLOG) per(i, MAXN - 1, 0) if (i & (1 << bit)) { dp[i ^ (1 << bit)] += dp[i]; }
}
void backward2(ll dp[]){ // remv. super sets contr. from this set.
    fr(bit, MLOG) fr(i, MAXN) if (i & (1 << bit)) { dp[i ^ (1 << bit)] -= dp[i]; }
}
ll freq1[MAXN];
ll freq2[MAXN];

void solve()
{
    int n;
    cin>>n;
    int arr[n];
    for(int i=0; i<n; i++){
        cin>>arr[i];
        freq1[arr[i]]++;
        freq2[arr[i]]++;
    }
    forward1(freq1);
    forward2(freq2);
    for(int i=0; i<n; i++){
        ll ans1 = freq1[arr[i]];
        ll ans2 = freq2[arr[i]];
        ll ans3 = n - freq1[(MAXN-1)^arr[i]]; // tilde of x
        cout<<ans1<<" "<<ans2<<" "<<ans3<<endl;
    }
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