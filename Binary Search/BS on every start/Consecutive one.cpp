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
void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}

int n,k;
vector<int> arr, pre;

int numZeros(int st, int en){
    return ((en-st+1)-(pre[en]-(st>0?pre[st-1]:0)));
}

bool check(int st, int en){
    return numZeros(st,en)<=k;
}

void solve()
{
    cin>>n>>k;
    arr.assign(n,0);
    pre.assign(n,0);    
    for(int i=0;i<n;i++){
        cin>>arr[i];
        if(i)pre[i] = (arr[i]==1) + pre[i-1];
        else pre[i] = (arr[i]==1);
    }

    int maxLen = 0;
    for(int i=0;i<n;i++){
        int lo = i, hi = n-1, ans = i-1;
        while(lo<=hi){
            int mid = lo + (hi-lo)/2;
            if(check(i,mid)){
                ans = mid;
                lo = mid+1;
            }
            else hi = mid-1;
        }
        maxLen = max(maxLen, ans-i+1); // for len // but for subarrs cnt += ans-i+1; // don't maximise just add. 
    }
    cout<<maxLen<<endl;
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