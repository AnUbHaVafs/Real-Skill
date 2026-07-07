#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define SET(p) memset(p, -1, sizeof(p))
#define CLR(p) memset(p, 0, sizeof(p))
#define pii pair<int, int>
#define ALL(x) (x).begin(), (x).end()
#define psi pair<string, int>
#define pb push_back
#define f first
#define s second
#define mp(x, y) make_pair(x, y)
#define two(X) (1<<(X))
#define IOS ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
const int MOD = 1e9+7;
const int INF = 1e9;
const ll LLINF = 1e18;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int kdx[8] = {2, 1, -1, -2, -2, -1, 1, 2};
int kdy[8] = {-1, -2, -2, -1, 1, 2, 2, 1};
#define printArr(arr, n)        \
    do {                        \
        for(int i = 0; i < n; i++) \
            cout << arr[i] << " "; \
        cout << endl;           \
    } while(0)

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

// generating solutions has to everything with the transitions that we have set
// For curr state, find out the transition which you take to fin dout the optimal value & make the changes / generate accor. to taht particualr transition.

string x,y;
int n,m;
int dp[5005][5005];
int back[5005][5005];

// rec(l1,l2) -> min diff utility len from x[l1...] & y[l2...]
int rec(int l1, int l2){

    if(l1==n && l2==m)return 0;

    if(dp[l1][l2]!=-1){
        return dp[l1][l2];
    }

    int ans = 1e9;
    if(l1<n){
        if(rec(l1+1,l2)+1<ans){ // +x[l1]
            ans = rec(l1+1,l2)+1;
            back[l1][l2] = 0;
        }
    }
    if(l2<m){
        if(rec(l1,l2+1)+1<ans){ // -y[l2]
            ans = rec(l1,l2+1)+1;
            back[l1][l2] = 1;
        }
    }
    if(l1<n && l2<m && x[l1]==y[l2]){ // x[l1]
        if(rec(l1+1,l2+1)+1<ans){
            ans = rec(l1+1,l2+1)+1;
            back[l1][l2] = 2;
        }
    }

    return dp[l1][l2] = ans;
}

void generate(int l1, int l2){
    if(l1==n && l2==m)return;
    int ch = back[l1][l2];
    if(ch==0){
        cout<<"-"<<x[l1]<<" ";
        generate(l1+1,l2);
    }else if(ch==1){
        cout<<"+"<<y[l2]<<" ";
        generate(l1,l2+1);
    }else{
        cout<<x[l1]<<" ";
        generate(l1+1,l2+1);
    }
}

void solve()
{
    cin>>x>>y;
    n = x.length();
    m = y.length();
    SET(dp);
    SET(back);
    cout<<rec(0,0)<<endl; // diff utility len
    generate(0,0); // TC = O(ans)
}

int main()
{
    IOS
    int tt = 1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}