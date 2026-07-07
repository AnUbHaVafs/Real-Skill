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

int n;
int arr[100100];

ll t[400100]; // 4*N

void build(int index, int l, int r){ // i->{2*i, 2*i + 1} & merging logic (accum. value at each node)
    if(l==r){
        t[index] = 1LL*arr[l];
        return;
    }
    
    int mid = (l+r)/2;
    build(2*index,l,mid);
    build(2*index+1,mid+1,r);
    t[index] = t[2*index] + t[2*index+1]; // merging logic of the ST
}

void update(int index, int l, int r, int pos, int val){ // logN time = (dfs traversal to detect & on return merging logic)
    if(pos<l||pos>r){return;} // if pos lies in [l..r] or not
    if(l==r){
        t[index] = val;
        arr[l] = val; // arr can also be change
        return;
    }
    
    int mid = (l+r)/2;
    update(2*index,l,mid,pos,val);
    update(2*index+1,mid+1,r,pos,val);
    t[index] = t[2*index] + t[2*index+1]; // to update the accumulated node values for this update.
}

ll query(int index, int l, int r, int lq, int rq){
    if(l>rq||r<lq){return 0;} // if [lq...rq] & [l...r] do not intersect
    if(lq<=l&&r<=rq){
        return 1LL*t[index];
    }

    int mid = (l+r)/2;
    return query(2*index,l,mid,lq,rq) + query(2*index+1,mid+1,r,lq,rq);
}

void solve()
{
    cin>>n;
    for(int i=0; i<n; i++){
        cin>>arr[i];
    }
    build(1,0,n-1); // (1,0,n-1)->root node
    int q;
    cin>>q;
    while(q--){
        int ch; // choice
        cin>>ch;
        if(ch==1){
            int x,v;
            cin>>x>>v;
            update(1,0,n-1,x-1,v);
        }
        else{
            int l,r;
            cin>>l>>r;
            cout<<query(1,0,n-1,l-1,r-1)<<endl;
        }
    }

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