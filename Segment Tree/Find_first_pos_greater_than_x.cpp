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

struct node{
    int max;
    node(){
        max=0;
    }
};

node merge(node a, node b){
    node ans;
    ans.max = max(a.max, b.max);
    return ans; 
}

int arr[200100];
node t[800100]; // voh joh node hai naa voh bss store hai ek arr mein.

void build(int id, int l, int r){
    if(l==r){
        //leaf node
        t[id].max = arr[l]; //very imp. initial sum taken is 0
        return;
    }
    int mid = (l+r)/2;
    build(2*id,l,mid);
    build(2*id+1,mid+1,r);
    t[id] = merge(t[2*id],t[2*id+1]);
}

void update(int id, int l, int r, int pos, int val) { // agr yeh pos is range [l..r] mein lie krta hain toh usko update krke aao by val.
    if(pos<l||pos>r){ // update toh tabhi krenge jb pos range mein ho // either do this pruning or apply if else in transitions only
        return;
    }
    if(l==r){
        t[id].max -= val;
        return;
    }
    int mid = (l+r)/2;
    update(2*id,l,mid,pos,val);
    update(2*id+1,mid+1,r,pos,val);
    t[id] = merge(t[2*id],t[2*id+1]);
}

int query(int id, int l, int r,int rq) { // joh-joh intersect area hai [lq...rq] ka with [l...r] uski value leke aao
    if(t[id].max<rq){return 0;} // if req > both sides then this case will execute
    if(l==r){
        return l;
    }
    int mid = (l+r)/2;
    if(t[2*id].max>=rq){
        return query(2*id,l,mid,rq);
    }
    else{
        return query(2*id+1,mid+1,r,rq);
    }
}

// PB: (CSES)

void solve()
{
    int n,q;
    cin>>n>>q;
    for(int i=1; i<=n; i++){
        cin>>arr[i];
    }
    build(1,1,n);
    while(q--){
        int rq;
        cin>>rq;
        int idx = query(1,1,n,rq); // give me the first index where arr[i]>=x;
        if(idx!=0){
            update(1,1,n,idx,rq);
            cout<<idx<<" ";
        }
        else cout<<"0"<<" ";
    }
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