#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;

const int MAXM = 55;
const int MAXN = 15;
int N,M;
int happ[MAXM][MAXN];
int dp[MAXM][(1<<MAXN)];

// Students Happiness
/*
    There are N N ranks and M M students in a class. 
    Each student has a happiness value for the rank in the class he gets. 
    The i t h i th student gets h a p p y [ i ] [ j ] happy[i][j] on getting a rank j j. 
    's ok to not assign a rank to some students (they get 0 0 happiness). At most one student can be assigned to a rank. 
    The total happiness of the assignment can be calculated as the sum of happiness of each of the students in the class. 
    Find the maximum total happiness that can be achieved by assigning students to ranks.
*/

// rank is mask since rank size is smaller 
// TC = O(M*(2^N)*N);
// generally deal with 0-index since bits start from 0-index too
int rec(int level, int rankMask){
    if(level==M)return 0;
    if(dp[level][rankMask]!=-1){
        return dp[level][rankMask];
    }
    int ans = 0; 
    ans = max(ans, rec(level+1, rankMask)); // don't assign any rank - no change in mask
    for(int j=0; j<N; j++){ // j ranks poss.
        if((rankMask & (1<<j))==0){ // checking if jth rank is not already assigned
            ans = max(ans, happ[level][j] + rec(level+1, rankMask | (1<<j))); // set the jth bit with 1 and call for next level/student
        }
    }
    return dp[level][rankMask] = ans;
}

void solve()
{
    cin>>N>>M;
    for(int i=0; i<M; i++){
        for(int j=0; j<N; j++){
            cin>>happ[i][j];
        }
    }
    SET(dp);
    cout<<rec(0,0)<<endl;
}

int main()
{
    IOS
    int tt;
    cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}