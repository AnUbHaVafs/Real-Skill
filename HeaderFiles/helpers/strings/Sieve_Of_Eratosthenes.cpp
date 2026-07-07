#include <bits/stdc++.h>
using namespace std;

// Note: n should be samller (<= 10^7)
// T.C. = O(n*logn*logn) = n*(1/2 + 1/3 + 1/4 + 1/5 + ...)

int reverseInt(int x) {
    string s = to_string(x);
    reverse(s.begin(), s.end());
    return stoi(s);
}

int findAllPrimesLessThanAndEqualTo(int n)
{
    // for a number i : mark all numebers to false which are greater than and equal to i*i and are 
    // multiples of i
    vector<bool> primes(n+1,true);
    for(int p=2; p*p<=n; p++){
        if(primes[p]==true){
            for(int i=p*p; i<=n; i+=p){
                primes[i]=false;
            }
        }
    }
    int cnt = 0;
    for(int p=2;p<=n;p++){
        if(primes[p]==true){
            cnt+=p;
        }
    }
    return cnt;
}

int main()
{
    int n;
    cin>>n;
    int mn = min(n, reverseInt(n));
    int mx = max(n, reverseInt(n));
    // cout<<mn<<" "<<mx<<endl;
    cout << findAllPrimesLessThanAndEqualTo(mx) - findAllPrimesLessThanAndEqualTo(mn-1) << endl;
}
