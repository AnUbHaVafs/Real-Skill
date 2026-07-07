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

const int N = 100100;
int arr[N];
int n;
vector<int> pos;

bool check1(int mid){
    if(mid==n-1)return 1;
    if(arr[mid]>arr[mid+1])return 1;
    return 0;
}

int check2(int mid, int k){
    if(arr[mid]==k)return 1;
    return (arr[mid]>k) ? 2 : 0;
}


void binarySearchIncArr(int lo, int hi, int k){
    while(lo<=hi){
        int mid = lo + (hi-lo)/2;
        if(check2(mid,k)==1){
            pos.pb(mid);
            return;
        }
        else if(check2(mid,k)==2){
            hi = mid - 1;
        }
        else lo = mid + 1;
    }
}

void binarySearchDecArr(int lo, int hi, int k){
    while(lo<=hi){
        int mid = lo + (hi-lo)/2;
        if(check2(mid,k)==1){
            pos.pb(mid);
            return;
        }
        else if(check2(mid,k)==2){
            lo = mid + 1;
        }
        else hi = mid - 1;
    }
}

void solve()
{
    int q;
    cin>>n>>q;
    for(int i=0; i<n; i++){
        cin>>arr[i];
    }

    int lo = 0,  hi = n-1, ans = -1;
    while(lo<=hi){
        int mid = lo + (hi-lo)/2;
        if(check1(mid)==1){
            ans = mid;
            hi = mid-1;
        }
        else lo = mid+1;
    }

    while(q--){
        int k;
        cin>>k;
        if(k==arr[ans]){
            cout<<ans+1<<endl;
            continue;
        }
        pos.clear();
        binarySearchIncArr(0,ans,k);
        binarySearchDecArr(ans,n-1,k);
        for(auto v: pos){
            cout<<v+1<<" ";
        }
        cout<<endl;
    }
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