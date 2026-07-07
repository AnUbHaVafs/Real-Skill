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

// node = {evens}
// node = {minVal, cnt} etc.

struct node{
    int evens;
    node(int ev=0){
        evens = ev;
    }
};

node merge(const node &a, const node &b){
    node ans;
    ans.evens = a.evens + b.evens;
    return ans; 
}

int arr[100100];
node t[400100]; // voh joh node hai naa voh bss store hai ek arr mein.

void build(int id, int l, int r){
    if(l==r){
        //leaf node
        t[id].evens = (arr[l]%2==0 ? 1 : 0); // very imp. initial sum taken is 0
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
        t[id].evens = (val%2==0 ? 1 : 0);
        arr[pos] = val;
        return;
    }
    int mid = (l+r)/2;
    update(2*id,l,mid,pos,val);
    update(2*id+1,mid+1,r,pos,val);
    t[id] = merge(t[2*id],t[2*id+1]);
}

node query(int id, int l, int r,int lq, int rq) { // joh-joh intersect area hai [lq...rq] ka with [l...r] uski value leke aao
    if(lq>r||l>rq){ // if both ranges are not intersecting
        return node(); // this becomes diff in this query pruning case bc it becomes harder to figure out what to return 
    }
    // upper level ki nodes ka case (base case)
    if(lq<=l&&r<=rq){
        return t[id];
    }
    // ab likhenge agar intersection hai toh kitna intersaction hai -- yah toh left part se ayega yah right part se ayega
    int mid = (l+r)/2;
    return merge(query(2*id,l,mid,lq,rq), query(2*id+1,mid+1,r,lq,rq));
}

// Pb: 
// update: [a...b] by u
// query: k index.

void solve()
{
    int n;
    cin>>n;
    for(int i=0; i<n; i++){
        cin>>arr[i];
    }
    build(1,0,n-1);
    int q;
    cin>>q;
    while(q--){
        int ch;
        cin>>ch;
        if(ch==1 || ch==2){
            int l,r;
            cin>>l>>r;
            l--;
            r--;

            node ans = query(1,0,n-1,l,r);
            if(ch==1){
                cout<<ans.evens<<endl;
            }else{                
                cout<<((r-l+1) - ans.evens)<<endl;
            }

        }else{
            int x,y;
            cin>>x>>y;
            x--;
            update(1,0,n-1,x,y);
        }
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