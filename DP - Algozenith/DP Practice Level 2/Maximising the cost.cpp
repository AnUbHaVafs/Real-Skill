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
const ll inf = 1e18;

string s;
int K,M,n;
int cost[26][26];
ll dp[101][101][26];
bool done[101][101][26];

ll rec(int level, int k, int prev_char){
    // pruning
    // base case
    if(k<0)return -inf;
    if(level==n){
        return (ll)0;
    }

    // cache check
    if(done[level][k][prev_char]){
        return dp[level][k][prev_char];
    }
    // compute and transition
    ll ans = -inf;
    for(int i=0; i<26; i++){
        if(i==s[level]-'a'){
            ans = max(ans, (ll)cost[prev_char][i] + rec(level+1, k, i));
        }
        else{
            ans = max(ans, (ll)cost[prev_char][i] + rec(level+1, k-1, i));
        }
    }
    // save and return
    dp[level][k][prev_char] = ans;
    done[level][k][prev_char] = true;
    return ans;
}

void solve()
{
    cin>>s>>K;
    cin>>M;
    n = s.length();
    memset(cost, 0, sizeof(cost));
    for(int i=0; i<M; i++){
        char c1,c2;
        int c;
        cin>>c1>>c2>>c;
        cost[c1-'a'][c2-'a'] = c;
    }
    for(int i=0; i<101; i++){
        for(int j=0; j<101; j++){
            for(int k=0; k<26; k++){
                dp[i][j][k] = -1;
                done[i][j][k] = false;
            }
        }
    }
    ll ans = -inf;
    for(int i=0; i<26; i++){
        if(i == s[0]-'a'){
            ans = max(ans, rec(1, K, i));
        }
        else{
            ans = max(ans, rec(1, K-1, i));
        }
    }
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