#include<bits/stdc++.h>
using namespace std;

void simple_sieve(int limit, vector<int> &all_primes)
{
    vector<bool> primes(limit+1,true);
    for(int p=2; p*p<limit; p++){
        if(primes[p]==true){
            // NOTE: i<limit but not i<=limit, sincewe are storing primes from 0 to limit-1 and then limit - (2*limit-1) and so on.
            for(int i=p*p; i<limit; i+=p){
                primes[i]=false;
            }
        }
    }
    for(int p=2;p<limit; p++){
        if(primes[p]==true){
            all_primes.push_back(p);
            cout<<p<<" ";
        }
    }
}

// T.C. = O(n*logn*logn) (same as SOE)
// S.C. = O(sqr(n)) --> reduced from n to sqrt(n) --> main motto and CPU caching support too.

// creating segments of sqrt(n) from 0 to n-1.
void segmented_sieve(int n){
    int limit = floor(sqrt(n)) + 1;
    vector<int> primes;
    simple_sieve(limit,primes);
    int low = limit;
    int high = 2*limit;

    while(low<n){
        if(high>n){
            high=n;
        }
        bool mark[limit+1];
        memset(mark, true, sizeof(mark));
        // find all primes now from range [low..high] using above calculated primes from [0...sqrt(n)]
        for(int p = 0; p<primes.size(); p++){
            // find the multiple of this primes[p] prime no. in this range [low..high]
            int loLim = floor(low/primes[p]) * primes[p];
            if(loLim<low){
                loLim+= primes[p];
            }
            for(int j=loLim; j<high; j+=primes[p]){
                mark[j-low]=false;
            }
        }

        for(int i=low; i<high; i++){
            if(mark[i-low]==true){
                cout<<i<<" ";
            }
        }

        low += limit;
        high += limit;
    }
}

int main(){
    int n;
    cin>>n;
    segmented_sieve(n);
    return 0;
}