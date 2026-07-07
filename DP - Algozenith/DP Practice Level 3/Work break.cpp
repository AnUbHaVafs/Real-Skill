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

int N;
string s;
int n;
// vector<string> words;
unordered_map<string, bool> words;
int dp[301];

int rec(int level){ // can we split the string s from [0..level] using words dict ending at i
    // pruning
    // base case
    if(level==0)return 1;

    // cache check
    if(dp[level]!=-1){
        return dp[level];
    }
    // compute and transition
    int ans = 0;
    // iterate over last 20 charcters and try to match this with any word in dict and solve for that subproblem //form 2
    for(int j=1; j<=20 && j<=level; j++){
        if(words.find(s.substr(level-j, j))!=words.end()){
            ans = rec(level-j);
            if(ans){
                ans = 1;
                break;
            }
        }
    }
    // save and return
    return dp[level] = ans;
}

void solve()
{
    cin>>n;
    cin>>s;
    N = s.length();
    unordered_map<string, bool> wordsCopy;
    for(int i=0; i<n; i++){
        string t;
        cin>>t;
        wordsCopy[t]=1;
    }
    words = wordsCopy;
    SET(dp);
    string ans = rec(N) ? "Yes" : "No";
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