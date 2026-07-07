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

void build(int id, int l, int r){
    if(l==r){
        t[id].cnt = 0;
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
                                   // In case a particular x val can be inserted multiple times then multiset property will be used 
                                   // t[id] += 1; // for insert
                                   // t[id] -= 1 (if not zero) // for remove
        return;
    }
    int mid = (l+r)/2;
    update(2*id,l,mid,val,type);
    update(2*id+1,mid+1,r,val,type);
    t[id] = merge(t[2*id], t[2*id+1]);
}

int query(int id, int l, int r, int k){
    if(l==r){
        return l; //kth-smallest element
    }

    int mid = (l+r)/2;
    if(k<=t[(id<<1)].cnt){
        return query((id<<1),l,mid,k);
    }
    else{
        return query((id<<1|1),mid+1,r,k-t[(id<<1)].cnt);
    }
}

void solve()
{
    int n,q;
    cin>>n>>q;
    build(1,0,n-1);
    while(q--){
        char type, ele;
        cin>>type>>ele;
        if(type=='+'){
            update(1,0,n-1,ele-'0',1);
        }
        else if(type=='-'){
            update(1,0,n-1,ele-'0',0);
        }
        else if(type=='?'){
            cout << query(1,0,n-1,ele-'0') << endl;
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