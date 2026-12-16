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
const ll INF = LLONG_MAX / 4;

int len, D;
ll N;
string strN;
ll pw[20];
ll dp[20][2][2];

ll rec(int level, int tlo, int started){
    // base case
    if(level==len){
        return 0;
    }
    // cache check
    if(dp[level][tlo][started]!=-1){
        return dp[level][tlo][started];
    }
    // compute and transitions
    int lo = 0;
    if(tlo==1){
        lo = strN[level]-'0';
    }
    int hi = 9;

    ll ans = INF;
    for(int i=lo; i<=hi; i++){
        // digit D is forbidden, except as a leading zero (not yet started)
        if(i==D && (started || i!=0)) continue;

        int ntlo = tlo;
        if(i!=strN[level]-'0') ntlo = 0;
        int nstarted = started;
        if(i!=0) nstarted = 1;

        ll sub = rec(level+1, ntlo, nstarted);
        if(sub==INF) continue;
        ans = min(ans, pw[len-level-1] * i + sub);
    }
    // save and return
    return dp[level][tlo][started] = ans;
}

void solve()
{
    cin>>N>>D;
    strN = "0" + to_string(N);   // extra leading zero: answer may be longer than N
    len = strN.length();
    SET(dp);
    cout<<rec(0,1,0)<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    pw[0] = 1;
    for(int i=1;i<20;i++) pw[i] = pw[i-1]*10;
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}