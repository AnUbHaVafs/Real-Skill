#include<bits/stdc++.h>
using namespace std;

/* 
  learnings:
  1. Game is always calcuated at dynamic turns and not in the end config directly.
  2. if there is range like {k varies from 1..13} then think of map or freq arr only and use it to get ans
  3. array config can be store in casching if encoded to unique number like in this base-3
  4. In 2nd version of this question DTT2.cpp: we directly used base-3 rather then count
     in which: 
     1. we can directly access the size/index count in array 3-base representation of numbers
            4  3  2  1  0
        n = [1, 0, 2, 2, 1]
     get count of size 2(or 3 in 1-based indexing)
     then divide n/3^(size(=2)) -> this will bring that digit/count to rightmost bit and get that bit using
     (n/(3^size))%3 --> represnt the count of size p in base-3 represntation

     2. if we want to decrease the count by 1 of size p;
     then subtract n = n-(3^size) (if size is 0 based index)
*/

bool validTriangle(int i, int j, int k){
    return (i+j>k) && (j+k>i) && (k+i>j);
}

int commonTriples(vector<int> &count, int remCards){
    /// pruning
    /// base case
    if(remCards<3)return 0;

    //--- Encoding Start-----//
    // encode count in ternary representation since count of each size can vary from 0,1,2 and 
    // only these digits are used represent a number in base 3
    // also to encode a configuration og player's hand with unique number to store it and cache it.
    // count represnts a ternary number or base-3 no. and we are encoding it to base-10
    // int base10Encoding=0;
    int base10Encoding = 0, base = 1;
    for (int i = 1; i <= 13; i++)
    {
        base10Encoding += count[i] * base;
        base *= 3;
    }
    // 13 sizes with each size can have 3 values (counts - 0,1,2) ==> 13^3 = 15.9 million
    static int dp[1600000];
    static bool initialized = false;
    if(!initialized){
        memset(dp,-1,sizeof(dp));
        initialized=true;
    }
    //--- Encoding End -----//

    /// cache check
    if(dp[base10Encoding]!=-1){
        return dp[base10Encoding];
    }
    /// compute and transition
    int maxCommonTriples=0;
    // either we can use directly the encoding or we can use count freq arr which is simpler
    for(int i=1;i<=13;i++){
        if(count[i]==0)continue;
        count[i]--;
        for(int j=i;j<=13;j++){
            if(count[j]==0)continue;
            count[j]--;
            for(int k=j;k<=13;k++){
                if(count[k]==0)continue;
                if(validTriangle(i,j,k)){
                    count[k]--; //  we take this kth size (rank) card
                    int commonTriplesCount = 1 + commonTriples(count, remCards - 3);
                    maxCommonTriples = max(maxCommonTriples, commonTriplesCount);
                    count[k]++; // we don't take this rank card and proceed further // simple backtracking
                }
            }
            count[j]++;
        }
        count[i]++;
    }

    /// save and return
    dp[base10Encoding] = maxCommonTriples;
    return maxCommonTriples;
}

int main(){
    int N;
    bool firstturn=true;
    while(cin>>N && N!=0){
        if(!firstturn){
            cout<<endl;
        }
        firstturn=false;
        vector<int> count1(14,0);
        vector<int> count2(14,0);
        int pt1=0, pt2=0;
        for(int i=0;i<N;i++){
            int card;
            cin>>card;
            // cout<<card<<endl;
            // player 1 turn
            if(i%2==0){
                count1[card]++;
                if(count1[card]==3){
                    count1[card]=0;
                    pt1++;
                }
                // cout<<count1[card]<<endl;
            }
            // player 2 turn
            else{
                count2[card]++;
                if(count2[card]==3){
                    count2[card]=0;
                    pt2++;
                }
                // cout<<count2[card]<<endl;
            }
        }
        int remCards1 = (N + 1) / 2 -  (pt1*3); // if N = 7 then 4 for player 1 and 3 for player 2
        int remCards2 = (N) / 2 - (pt2*3);

        int ct1 = commonTriples(count1, remCards1);
        int ct2 = commonTriples(count2, remCards2);

        if(pt1>pt2){
            cout<<"1";
        }
        else if(pt2>pt1){
            cout<<"2";
        }
        else{
            if(ct1>ct2){
                cout<<"1";
            }
            else if(ct2>ct1){
                cout<<"2";
            }
            else{
                cout<<"0";
            }
        }
    }
}