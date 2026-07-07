#include<bits/stdc++.h>
using namespace std;

// Time Complexity: O(n log n)
// Auxiliary Space: O(n)

void sieve_of_sundaram(int n){
    // generate prime number from 2*n + 1
    // so we reduce n to nNew 
    int nNew = (n-1)/2;

    bool marked[nNew+1];
    memset(marked, true, sizeof(marked));

    // all prime numbers are odd except 2 
    // odd no. has form of 2k + 1, and if theu are unmarked means k has to of the form of (i+j+2ij) where
    // 1 <= i <= j

    for(int i=1;i<=nNew; i++){
        for(int j=i; (i+j+2*i*j)<=nNew; j++){
            marked[i+j+2*i*j] = false;
        }
    }

    // since all prime no. are odd except 2
    if(n>=2)cout<<"2"<<" ";

    for(int i=1;i<=nNew; i++){
        if(marked[i]==true){
            // print (2*i + 1) -> these are the primes no.s then
            cout<< (2*i + 1) <<" ";
        }
    }
}

int main(){
    int n;
    cin>>n;
    sieve_of_sundaram(n);
    return 0;
}