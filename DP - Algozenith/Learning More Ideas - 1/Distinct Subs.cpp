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

// Pb - count distinct subsqs of s
// Soln. - DISTINCT --> extend only the subsqs generated from "prev occurence of char" till curr index.
//         (bc prev occu of char se phle chars ko extend krege toh same generate hojaynege joh last occur ne kiye hain)

// dp[i] -> # of distinct subsqs generated using char i, which was not seen before.
// due to presence of empty char "" present at front in both prefix and dp arr, to correspond to string s, we do i-1
// So, 1-index dp arr pr prefix arr == 0-index string s

void solve()
{
    int n;
    string s;
    cin>>s;
    n = s.length();

    int prefix[n+1]; // total distinct subsq count till i 
    int last[26];
    int dp[n+1]; // "" - empty subs bhi chahiye (hence, n+1) // # of dis subs at [0...i] ending at i
    memset(last, -1, sizeof(last));

    dp[0]=1; // ""
    prefix[0]=1; // ""->1

    for(int i=1; i<=n; i++){
        dp[i] = prefix[i-1]; // prefixSum till [0...r]
        if(last[s[i-1]-'a']!=-1){ // if l exists
            dp[i] -= prefix[last[s[i-1]-'a']-1]; // prefix[r] - prefix[l-1]
        }
        prefix[i] = prefix[i-1] + dp[i];
        last[s[i-1]-'a'] = i;
    }

    cout<<prefix[n]-1<<"\n";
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


int distinctSubseqII(string s) {
    const int mod = 1e9+7;
    int n = s.length();
    int prefix[n+1];
    int dp[n+1]; // no of distinct subsqs ending at curr char i by appending prev posn. chars
    memset(dp,0,sizeof(dp));
    memset(prefix,0,sizeof(prefix));
    prefix[0] = 1; // ""
    dp[0] = 1; // 1 distinct subsq.
    int last[26];
    memset(last, -1, sizeof(last));
    for(int i=1; i<=n; i++){
        dp[i] = prefix[i-1];
        if(last[s[i-1]-'a']!=-1){
            int idx = last[s[i-1]-'a']; // 0-based index of string char
            dp[i] -= prefix[idx];
            dp[i] %= mod;
        }
        last[s[i-1]-'a'] = i-1;
        prefix[i] = prefix[i-1] + dp[i]; // count of all distinct subsqs. forming till i
        prefix[i] %= mod;
        // cout<<prefix[i]<<endl;
    }
    return (((prefix[n]-1)%mod)+mod)%mod; // remove empty "" subsqs
}