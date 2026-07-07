#include <bits/stdc++.h>
using namespace std;

int N;
int X[101];
int dp[101][100001];

int rec(int level, int left)
{
    // pruning
    if (left < 0)
    {
        return 0;
    }
    // base case
    if (level == N)
    {
        if (left == 0)
        {
            return 1;
        }
        else
            return 0;
    }
    // cache check
    if (dp[level][left] != -1)
        return dp[level][left];
    // compute and transitions
    int ans = 0;
    if (rec(level + 1, left) == 1)
    {
        ans = 1;
    }
    else if (rec(level + 1, left - X[level]))
    {
        ans = 1;
    }
    // save and return
    return dp[level][left] = ans;
}

// To trace the transitions -> 1. Recheck (given below), 2. Backptr (in later)
// Add. Note: In order to print longest path -> first print the one with taken cond. (in case both gives 1/ valid result)
// and in order to print shortes path -> first print the one with not taken cond.

// In backptr arr:
// among all the transitions at curr level, we store that trans. whcih gives us the ans with some id/key correspondig to that trans.
void printSet(int level, int left){
    // base case
    if(level==N){
        return;
    }
    
    // cache check
    // find the correct transition
    if(rec(level+1,left)==1){  // dont' take
        printSet(level+1,left);
    }
    else if(rec(level+1, left-X[level])){ // take
        cout<<X[level]<<" "; // can store in vector as well
        printSet(level+1,left-X[level]);
    }
    // save and return
    return;
}

int main()
{
    int n;
    cin >> n;
    N = n;
    for (int i = 0; i < n; i++)
    {
        cin >> X[i];
    }
    memset(dp, -1, sizeof(dp)); // O(#S) + (O(#dp)= O(S)(1 + O(#T)))
    int Q;
    cin >> Q;
    while (Q--)
    {
        int T;
        cin >> T;
        if(rec(0, T)==1){
            printSet(0,T);
        }
        else{
            cout<<"not found";
        }
    }
    return 0;
}

// thinking

// 1. form 1
// 2. states and meaning:
/// dp(level,left) --> is there a subset from [level ... N-1] with sum left = 0/1
// 3. transitions --> dp(level, left) -- > dp(level+1, left) // don't take, dp(level+1, left-x[level]) // take
// 4. Check TC --> N*max(i)*N ==> N*T
// 5. code