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
#define el '\n'
#define yes cout << "YES" << el
#define no cout << "NO" << el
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

int arr[1010];
vector<bool> isSame;
int getFirstUnSortedIndex(int l, int r){
    for(int i=l;i<r;i++){
        if(!isSame[i])return i;
    }
    return -1;
}

void solve()
{
    int n,m;
    cin>>n>>m;
    fill(arr,arr+n,-1);
    isSame.resize(n);
    // unordered_map<int, unordered_map<int,bool>> isSame;
    vector<pii> unSorted;
    for(int i=0;i<m;i++){
        int t,l,r;
        cin>>t>>l>>r;
        --l;--r;
        if(t==1){
            for(int j=l;j<r;j++){
                isSame[j]=true;
            }
        }
        else{
            if(l==r)continue;
            unSorted.pb({l,r});
        }
    }

    int cnt = unSorted.size();
    vector<int> unSortedL;
    for(auto &p: unSorted){
        int l = getFirstUnSortedIndex(p.f,p.s);
        if(l==-1){
            cout<<"NO"<<endl;
            return;
        }
        unSortedL.pb(l);
    }
    sort(ALL(unSortedL));
    int mx = cnt+1;
    for(auto x: unSortedL){
        if(arr[x]==-1 && arr[x+1]==-1){
            arr[x]=mx;
            arr[x+1]=mx-1;
            mx--;
        }
        else if(arr[x]!=-1 && arr[x+1]==-1){
            arr[x+1]=mx-1;
            mx--;
        }
    }
    int d=1;
    cout<<"YES"<<endl;
    for(int i=0;i<n;i++){
        if(arr[i]!=-1){
            d=arr[i];
        }
        else{
            arr[i]=d;
        }
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

int main()
{
    IOS
    int tt=1;
    // cin >> tt;  
    while (tt--)
    {
        solve();
    }
    return 0;
}