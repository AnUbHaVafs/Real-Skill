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
    vector<int> eles;
};

node merge(const node &a, const node &b){
    node ans;
    std::merge(ALL(a.eles), ALL(b.eles), back_inserter(ans.eles));
    return ans; 
}

int arr[100100];
node t[400100]; // voh joh node hai naa voh bss store hai ek arr mein.

// MERGE SORT TREE (TC=O(nlogn), SC=O(Nlogn))
void build(int id, int l, int r){
    if(l==r){
        //leaf node
        t[id].eles.pb(arr[l]);
        return;
    }
    int mid = (l+r)/2;
    build(2*id,l,mid);
    build(2*id+1,mid+1,r);
    t[id] = merge(t[2*id],t[2*id+1]);
}

// void update(int id, int l, int r, int pos, int val) { // agr yeh pos is range [l..r] mein lie krta hain toh usko update krke aao by val.
//     if(pos<l||pos>r){ // update toh tabhi krenge jb pos range mein ho // either do this pruning or apply if else in transitions only
//         return;
//     }
//     if(l==r){
//         t[id].evens = (val%2==0 ? 1 : 0);
//         arr[pos] = val;
//         return;
//     }
//     int mid = (l+r)/2;
//     update(2*id,l,mid,pos,val);
//     update(2*id+1,mid+1,r,pos,val);
//     t[id] = merge(t[2*id],t[2*id+1]);
// }

//  # of elements >k [last occurence] in the range [lq..rq]
int query(int id, int l, int r,int lq, int rq, int k) {
    if(lq>r||l>rq){
        return 0;
    }
    if(lq<=l&&r<=rq){
        return t[id].eles.end() - upper_bound(ALL(t[id].eles), k);
    }
    int mid = (l+r)/2;
    return query(2*id,l,mid,lq,rq,k) + query(2*id+1,mid+1,r,lq,rq,k);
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
    // we need to change the orriginal arr here with last occurences
    unordered_map<int,int> lastOcc;
    for(int i=n-1; i>=0; i--){
        int temp = arr[i];
        if(lastOcc.find(arr[i])!=lastOcc.end()){
            arr[i] = lastOcc[arr[i]];
        }
        else{
            arr[i] = n;
        }
        lastOcc[temp] = i;
    }
    for(int i=0;i<n;i++){
        cout<<arr[i]<<" ";
    }cout<<endl;

    build(1,0,n-1);
    int q;
    cin>>q;
    while(q--){
        int l,r;
        cin>>l>>r;
        int ans = query(1,0,n-1,l,r,r);
        cout<<ans<<endl;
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