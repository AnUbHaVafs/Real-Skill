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
    int lazy_add;
    int lazy_set;
    ll sum;
    node(){
        lazy_add = 0; // aise value joh query mein na aaye
        lazy_set = 0; // aise value joh query mein na aaye
        sum = 0;
    }
};

node merge(node a, node b){ // merge hone se phle child nodes(a & b) unka lazy -> 0 ho chuka hota hai (so ismein lazy k bare mein sochna nhi hai)
    node ans;
    ans.sum = a.sum + b.sum;
    return ans;
}

#define MAXN 200100
int arr[MAXN];
node t[4*MAXN];

void push_down(int curr, int child){
    if(t[curr].lazy_set!=0){
        t[child].lazy_set = t[curr].lazy_set;
        t[child].lazy_add = 0;
    }
    else{
        if(t[child].lazy_set!=0){
            t[child].lazy_set += t[curr].lazy_add;
        }
        else{
            t[child].lazy_add += t[curr].lazy_add;
        }
    }
}

void push(int id, int l, int r){ // is node(id, l, r) pr lazy apply() kro & sidha push kro (2 atomic operations)
    if(t[id].lazy_add==0 && t[id].lazy_set==0) return;
    if(l!=r){
        push_down(id, id<<1);
        push_down(id, id<<1|1);
    }
    if(t[id].lazy_add!=0){
        t[id].sum += (r-l+1)*t[id].lazy_add;
        t[id].lazy_add = 0;
    }
    else if(t[id].lazy_set!=0){
        t[id].sum = (r-l+1)*t[id].lazy_set;
        t[id].lazy_set = 0;
    }
}

void build(int id, int l, int r){
    if(l==r){
        t[id].sum = arr[l];
        t[id].lazy_add = 0;
        t[id].lazy_set = 0;
        return;
    }
    
    int mid = (l+r)/2;
    build(2*id,l,mid);
    build(2*id+1,mid+1,r);
    t[id] = merge(t[2*id], t[2*id+1]);
}

void update(int id, int l, int r, int lq, int rq, int val, int u_type){
    push(id,l,r); // sbse phle is node ka value correct kro (apply()) and then niche nodes pr lazy push krdo bs.
    if(lq>r||l>rq) return;
    if(lq<=l && r<=rq){
        if(u_type==0){
            t[id].lazy_set = val;
        }
        else{
            t[id].lazy_add += val;
        }
        push(id,l,r); // VIMP. (iski correct value apply kro taaki merge k time pr anceestor node iski correct value use kre and push to child nodes autom.)
        // vaise bhi O(1) operation hai
        return;
    }
    int mid = (l+r)/2;
    update(2*id,l,mid,lq,rq,val, u_type);
    update(2*id+1,mid+1,r,lq,rq,val, u_type);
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
    int n,q;
    cin>>n>>q;
    for(int i=1; i<=n; i++){
        cin>>arr[i];
    }
    build(1,1,n);
    while(q--){
        int ch,a,b,x;
        cin>>ch;
        if(ch==1){
            cin>>a>>b>>x;
            update(1,1,n,a,b,x,1);
        }
        else if(ch==2){
            cin>>a>>b>>x;
            update(1,1,n,a,b,x,0);            
        }else{
            cin>>a>>b;
            node ans = query(1,1,n,a,b);
            cout<<ans.sum<<endl;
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