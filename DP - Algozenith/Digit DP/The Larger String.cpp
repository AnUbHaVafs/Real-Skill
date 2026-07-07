#include<bits/stdc++.h>
using namespace std;

const int mod = 1000000007;

string s;

int tt;// current test-case
int testcase[100010][2][2]; // which testcase dp array is storing for


int dp[100010][2][2]; // dp cache array.

// t1 -> tight for same as Q from start or not. 
// t2 -> tight for larger or same as Q from end or not.
int rec(int pos,int t1,int t2){
    if(pos==s.length()){
        if(t2==0 && t1==0)
            return 1;// 1 valid string found.
        else
            return 0;
    }
    if(testcase[pos][t1][t2]==tt){ // check if the saved value is relevant for this testcase.
        return dp[pos][t1][t2];
    }
    int ans = 0;
    for(char dig = 'A'; dig<='Z'; dig++){
        if(t1==1&&dig<s[pos])continue;
        
        int nt1 = t1;
        if(t1==1&&dig>s[pos]) nt1 = 0;
    
        int nt2;
        if(dig==s[pos]){
            nt2 = t2;
        }else if(dig>s[pos]){
            nt2 = 0;
        }else{
            nt2 = 1;
        }
        
        ans =(ans + rec(pos+1,nt1,nt2))%mod;
    }
    testcase[pos][t1][t2] = tt;
    return dp[pos][t1][t2]=ans;
}

int main(){
    int t;cin>>t;
    for(tt=1;tt<=t;tt++){
        cin>>s;
        cout<<rec(0,1,1)<<endl;
    }
}