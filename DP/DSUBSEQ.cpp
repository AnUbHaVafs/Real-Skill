#include <bits/stdc++.h>
using namespace std;

int n;
string S;
int MOD = 1e9+7;

void solve()
{
    string s;
    cin>>s;
    S=s;
    n = s.size();
    
    // prefixSum
    int prefixSum[n];
    memset(prefixSum,0,sizeof(prefixSum));
    // dp array // dp[i] --> total no. of ditinct subsqs ending at i // but we don't need it
    // rather we can directly update the prefixSum only

    unordered_map<char,int> lastPos;
    for(char c='A'; c<='Z'; c++){
        lastPos[c] = -1;
    }
    for(int i=0;i<n;i++){
        if(i==0){
            prefixSum[i] = 1;
        }
        else{
            int lpos = lastPos[S[i]];
            int l = max(lpos,0);
            int r = i;
            int count=0; // count of disnt. subsqs from ending at r;
            if(l==0){
                // count of dist. subsqs. from [0...r-1] = prefixSum[r-1]
                count = prefixSum[r-1];
            }
            else{
                // count of dist. subsqs. from [l...r-1] = count(0,r-1) - count(0,l-1)
                count = (prefixSum[r - 1] - prefixSum[l - 1] + MOD)%MOD;
            }
            if(lpos==-1){
                // since S[i] is a possible subsqs. itself
                count+=1;
            }
            count%=MOD;
            prefixSum[i] = (prefixSum[i-1] + count)%MOD;
        }
        lastPos[S[i]]=i;
    }
    cout<<prefixSum[n-1]+1;
}

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
        if(tt!=0)cout<<endl;
    }
    return 0;
}
