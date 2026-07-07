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
    // we need 2 values whether a node is marked lazy or not (use bool isLazy) & what's the lazy value (use lazy)
    // incase every value of lazy can be possible in ans too. So, we can use bool isLazy.
    int lazy;
    int sum;
    node(){
        lazy = 0; // aise value joh query mein na aaye
        sum = 0;
    }
};

node merge(node a, node b){ // merge hone se phle child nodes(a & b) unka lazy -> 0 ho chuka hota hai mtlb correct val already calculated hoti hai and push hojati hai unke bhi childs mmein(so ismein lazy k bare mein sochna nhi hai)
    node ans;
    ans.sum = a.sum + b.sum;
    return ans;
}

#define MAXN 100100
int arr[MAXN];
node t[4*MAXN];

void push(int id, int l, int r){ // is node(id, l, r) pr lazy apply() kro & sidha push kro (2 atomic operations)
    if(t[id].lazy!=0){
        // if there is a lazy, apply and push down
        // apply logic
        t[id].sum += (r-l+1)*t[id].lazy;

        // push down logix if not leaf
        if(l!=r){
            t[id<<1].lazy += t[id].lazy;
            t[id<<1|1].lazy += t[id].lazy;
        }

        // clear
        t[id].lazy = 0;
    }
}

// we dont even need build in this partixaular question everything is already marked as 0 in t[].
void build(int id, int l, int r){
    if(l==r){
        t[id].sum = arr[l];
        t[id].lazy = 0;
        return;
    }
    
    int mid = (l+r)/2;
    build(2*id,l,mid);
    build(2*id+1,mid+1,r);
    t[id] = merge(t[2*id], t[2*id+1]);
}

void update(int id, int l, int r, int lq, int rq, int val){
    push(id,l,r); // sbse phle is node ka value correct kro (apply()) and then niche nodes pr lazy push krdo bs.
    if(lq>r||l>rq) return;
    if(lq<=l && r<=rq){
        t[id].lazy += val;
        push(id,l,r); // VIMP. (iski correct value apply kro taaki merge k time pr anceestor node iski correct value use kre and push to child nodes autom.)
        // vaise bhi O(1) operation hai
        return;
    }
    int mid = (l+r)/2;
    update(2*id,l,mid,lq,rq,val);
    update(2*id+1,mid+1,r,lq,rq,val);
    t[id] = merge(t[2*id], t[2*id+1]);
}

node query(int id, int l, int r, int lq, int rq){
    push(id, l, r);
    if(l>rq||r<lq){
        return node();
    }
    if(lq<=l&&r<=rq){
        return t[id];
    }

    int mid = (l+r)/2;
    return merge(query(2*id,l,mid,lq,rq), query(2*id+1,mid+1,r,lq,rq));
}

void solve()
{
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