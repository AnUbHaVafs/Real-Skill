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
const int mod = 1e9 + 7;

int n;
int dp[300000];

int rec(int x){
    if(x==0){
        return 0;
    }
    if(dp[x]!=-1){
        return dp[x];
    }

    int ans = 0;
    for(int m=0; (1<<m)<=x; m++){
        if(rec(x-(1<<m))==0){
            ans=1;
            break;
        }
    }
    return dp[x] = ans;
}

void solve()
{
    cin>>n;
    // cout<<rec(n)<<endl;
    if(rec(n)){
        cout << "Vivek" << endl;
    }
    else{
        cout << "Abhishek" << endl;
    }
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;
    SET(dp);
    while (tt--)
    {
        solve();
    }
    return 0;
}