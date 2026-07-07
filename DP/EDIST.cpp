#include<bits/stdc++.h>
using namespace std;

int n,m;
string A,B;
int dp[2001][2001];

int rec(int i, int j){
    if(i==n)return m-j;
    if(j==m)return n-i;
    if(dp[i][j]!=-1)return dp[i][j];
    
    int ans=1e9;
    if(A[i]==B[j]){
        ans = rec(i+1,j+1);
    }
    else{
        // insert at i
        ans = min(ans, 1 + rec(i,j+1));
        // delete at i
        ans = min(ans, 1 + rec(i+1,j));
        // replace at i,j
        ans = min(ans, 1 + rec(i+1,j+1));
    }
    return dp[i][j] = ans;
}

int main(){
    int tt;
    cin>>tt;
    while(tt--){
        string a,b;
        cin>>a>>b;
        // if(a.size()<b.size()){
        //     string temp = a;
        //     a = b;
        //     b = temp;
        // }
        memset(dp,-1,sizeof(dp));
        n = a.size(), m = b.size(), A=a, B=b;
        cout<<rec(0,0);
        if(tt!=0)cout<<endl;
    }
    return 0;
}