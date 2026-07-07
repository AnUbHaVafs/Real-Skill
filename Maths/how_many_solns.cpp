//code for above queston


#include<bits/stdc++.h>
using namespace std;
#define ll long long
int mod=1e9+7;


//problem: cnt solutions of 1/a + 1/b = n
// when a & b are integers

void solve(ll n){
    //we are supposed to find out divisors of (n)^2
    //n--> p1^a1 . p2^a2 . p3^a3  , and for n^2 just multiply p1^(a1*2). p2^(a2*2) .p3^(a3*2)
    
    map<ll,ll>mpp; //to keep a1,a2,a3..
    for(ll i=2;i*i<=n;i++){
        ll cnt=0;
        while(n%i==0){
            n/=i;
            cnt++;
        }
        
        mpp[i]+= 2*cnt; //why 2*cnt since it was n square.
    }
    //in some cases if n=29 
    if(n>1){
        mpp[n]+=1*2;
    }
    
    //now apply the formula to find out number of divisors--> (a1+1)(a2+1)(a3+1)...
    
    bool sqr= true; //to check whether the number is a perfect square or not.
    ll ans=1;
    for(auto it:mpp){
        ans*= it.second+1; 
        ans%=mod;
        if(it.second%2)sqr=false; //if any of the expo is odd ,the number is not a perfect square (since you then cannot divide that by 2.)
    }
    
  
    //since for every divisor d, there also exists -d
    ans*= 2;
    ans%=mod;

    if(sqr){ //if the number was perfect square-->36 = (6*6) is a pair
        ans=(ans-1+mod)%mod; //SINCE (6,6) is counted twice.
    }
    
    cout<<ans<<"\n";
}


int main()
{   
    ll n;
    cin>>n;
   solve(n);


    return 0;
}
