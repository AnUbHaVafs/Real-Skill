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
    int cnt;
    node(int c = 0){
        cnt = c;
    }
};

node merge(node a, node b){ // merge hone se phle child nodes(a & b) unka lazy -> 0 ho chuka hota hai mtlb correct val already calculated hoti hai and push hojati hai unke bhi childs mmein(so ismein lazy k bare mein sochna nhi hai)
    node ans;
    ans.cnt = a.cnt + b.cnt;
    return ans;
}

#define MAXN 100100
int arr[MAXN];
node t[4*MAXN];
unordered_map<int,int> mapH;
int H[MAXN];

void build(int id, int l, int r){
    if(l==r){
        t[id].cnt = mapH.find(l)!=mapH.end() ? 1 : 0;
        return;
    }
    
    int mid = (l+r)/2;
    build(2*id,l,mid);
    build(2*id+1,mid+1,r);
    t[id] = merge(t[2*id], t[2*id+1]);
}

void update(int id, int l, int r, int val, int type){
    if(val>r||l>val) return;
    if(l==r){
        t[id] = (type==1) ? 1 : 0; // In set or distinct values (every range l..r (in l==r) it will have only one val ==> so cnt==1 for +x, & cnt=0 for -x)
        return;
    }
    int mid = (l+r)/2;
    update(2*id,l,mid,val,type);
    update(2*id+1,mid+1,r,val,type);
    t[id] = merge(t[2*id], t[2*id+1]);
}

int query(int id, int l, int r, int k){
    cout<<l<<" "<<r<<" "<<k<<endl; 
    if(l==r){
        return H[l]; //kth-largest element
    }

    int mid = (l+r)/2;
    if(k<=t[(id<<1|1)].cnt){
        return query((id<<1|1),mid+1,r,k);
    }
    else{
        return query((id<<1),l,mid,k-t[(id<<1|1)].cnt);
    }
}

void solve()
{
    int n;
    cin>>n;    
    for(int i=0; i<n; i++){
        cin>>H[i];
        mapH[H[i]] = i;
    }
    int P[n];
    for(int i=0; i<n; i++){
        cin>>P[i];
    }
    sort(H, H+n);
    build(1,0,n-1);
    int ans[n];
    for(int i=n-1; i>=0; i--){
        int k = P[i]+1;
        cout<<"kth largest to find: "<<k<<" for index "<<i<<endl;
        int height = query(1,0,n-1,k);
        cout<<"kth largest height: "<<height<<endl;
        ans[i] = mapH[height];
        update(1,0,n-1,height,0);
    }
    for(int i=0; i<n; i++){
        cout<<ans[i]<<" ";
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