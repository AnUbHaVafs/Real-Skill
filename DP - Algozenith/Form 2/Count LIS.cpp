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

int n;
int v[1001];
// vector<int> lis;
// int insertedAt[1001];

int rec(int level){
    if(level==0){
        return 1;
    }

}

void solve()
{
    cin>>n;
    for(int i=0; i<n; i++){
        cin>>v[i];
    }
    // cout<<rec(n-1)<<endl;
    int insertedAt[n];
    vector<int>lis;
    SET(insertedAt);
    for(int i=0; i<n; i++){
        if(lis.empty() || lis.back()<v[i]){
            lis.push_back(v[i]);
            insertedAt[i] = lis.size()-1;
        }
        else{
            auto it = lower_bound(lis.begin(), lis.end(), v[i]);
            *it = v[i];
            insertedAt[i] = it - lis.begin();
        }
    }
    int lisLen = lis.size();
    // cout<<lisLen<<endl;
    int cnt[n];
    memset(cnt,0,sizeof(cnt));
    int ans = 0;
    for(int i=0; i<n; i++){
        if(insertedAt[i]==0){
            cnt[i]=1;
        }
        else{
            for(int j=0; j<i; j++){
                if(v[j]<v[i] && insertedAt[j]==insertedAt[i]-1){
                    cnt[i] = (cnt[i] + cnt[j])%mod;
                }
            }
        }
        if(insertedAt[i]==lisLen-1){
            ans = (ans + cnt[i])%mod;
        }
    }
    // ans = ((ans)%mod+mod)%ans;
    cout<<ans<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}