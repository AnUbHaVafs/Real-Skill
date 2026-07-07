/*
  this recursive approach is correct but it gives TLE. BUTTT!!!
  If you could provide 1 more paramter which is weightedPrice rather than
  calculating it using for loop for every index (for every poss group at every index)
  you can reduce the time complexity.
  Actually, the weightedSum can be found using O(N) only rather than O(N^2).
  or in rec, O(1) only rather than O(N)-with loop. So, this gives TLE. 
  So, here we go with Iterative approach, although it will work with recursive appraoch as well.
  MISSING: implementation for fidning number of letters assigned to each key after min Price is cal.
*/


#include <bits/stdc++.h>
using namespace std;

using ll = long long;

int K,L;
char keys[90];
char letters[90];
unordered_map<char,int> freq;
ll dp[91][91];
vector<vector<ll>> prefixSum(91);

vector<string> ansCheck = {"ABCD", "EFG", "HIJK", "LM", "NOPQ", "RS", "TUV", "WXYZ"};

int getTrueAns(){
    int ans=0;
    int n = ansCheck.size();
    for(int i=0;i<n;i++){
        for(int j=0;j<ansCheck[i].size();j++){
            ans += (j+1)*freq[ansCheck[i][j]];
        }
    }
    return ans;
}

int l=0;
ll rec(int r, int k){
    // cout<<l<<r<<k<<endl;
    // cout<<"l"<<endl;
    // pruning
    if(l>r){
        return 0;
    }
    // base cases
    if(l==r){
        if(k>0)return (1*freq[letters[r]]);
        else return 1e9;
    }
    if(k==0){
        return 1e9;
    }
    // cache check
    if(dp[r][k]!=-1){
        return dp[r][k];
    }
    // compute and transitions
    ll minPrice = 1e9;
    for(int cnt=1;cnt<=(r-l+1);cnt++){
        ll keyPrice = 0;
        for(int i=1;i<=cnt;i++){
            keyPrice += (1LL*i*freq[letters[r-cnt+i]]);
        }
        cout<<keyPrice<<" "<<prefixSum[r-cnt+1][r]<<endl;
        minPrice = min(minPrice, rec(r-cnt,k-1) + keyPrice);
    }
    // save and return
    return dp[r][k] = minPrice;

}

void solve()
{
    //input
    cin>>K>>L;
    for(int i=0;i<K;i++)cin>>keys[i];
    for(int i=0;i<L;i++)cin>>letters[i];
    for(int i=0;i<L;i++){
        int fr;
        cin>>fr;
        freq[letters[i]] = fr;
    }
    //output
    // cout<<k<<" "<<l;
    // cout<<endl;
    // for(int i=0;i<k;i++)cout<<keys[i]<<" ";
    // cout<<endl;
    // for(int i=0;i<l;i++)cout<<letters[i]<<" ";
    // cout<<endl;
    // for(int i=0;i<l;i++){
    //     cout<<letters[i]<<"--> "<<freq[letters[i]]<<endl;
    // }
    // cout<<endl;

    // some optimizations in computations under recursion
    // memset(prefixSum,0,sizeof(prefixSum));
    // Precompute weighted prefix sums for prices
    // ll priceSum[91][91]; // Stores weighted sum for range [i, j]

    // void computePriceSums()
    // {
        for (int i = 0; i < L; i++)
        {
            prefixSum[i][i] = freq[letters[i]]; // Base case: 1 * freq[i]

            for (int j = i + 1; j < L; j++)
            {
                int weight = j - i + 1; // Position in key assignment
                prefixSum[i][j] = prefixSum[i][j - 1] + weight * freq[letters[j]];
            }
        }
    // }

    // recursion
    memset(dp,-1,sizeof(dp));
    ll ans = rec(L - 1, K);
    cout<<ans<<endl;
    // cout<<getTrueAns();
}

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        solve();
    }
    return 0;
}
