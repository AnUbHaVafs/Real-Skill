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

class Bits{
    public:
    ll x;
    Bits(ll num = 0){
        x = num;
    }

    bool test(int i){
        return (x & (1ll<<i));
    }

    void set(int i){
        x |= (1ll<<i);
    }

    void clear(int i){
        x &= ~(1ll<<i);
    }

    void flip(int i){
        x ^= (1LL << i);
    }

    bool all(){
        for(int i=0; i<60; i++){
            if(!test(i)){
                return false;
            }
        }
        return true;
    }

    bool any(){
        for(int i=0; i<60; i++){
            if(test(i))return true;
        }
        return false;
    }

    bool none(){
        return !any();
    }

    int count(){
        return __builtin_popcountll(x);
    }

    ll getVal(){
        return x;
    }
}b;

class Bits{
public:
    bitset<60> b;

    Bits(ll num = 0){
        b = bitset<60>(num);
    }

    bool test(int i){
        return b.test(i);
    }

    void set(int i){
        b.set(i);
    }

    void clear(int i){
        b.reset(i);
    }

    void flip(int i){
        b.flip(i);
    }

    bool all(){
        return b.all();
    }

    bool any(){
        return b.any();
    }

    bool none(){
        return b.none();
    }

    int count(){
        return b.count();
    }

    ll getVal(){
        return b.to_ullong();
    }
} B;


void solve()
{
    int type, i;
    cin>>type;
    switch(type){
        case 1:
            cin>>i;
            cout<<b.test(i)<<endl;
            break;
        case 2:
            cin>>i;
            b.set(i);
            break;
        case 3:
            cin>>i;
            b.clear(i);    
            break;
        case 4:
            cin>>i;
            b.flip(i);
            break;
        case 5:
            cout<<b.all()<<endl;
            break;
        case 6:
            cout<<b.any()<<endl;    
            break;        
        case 7:
            cout<<b.none()<<endl;    
            break;
        case 8:
            cout<<b.count()<<endl;    
            break;
        case 9:
            cout<<b.getVal()<<endl;  
            break;  
    }
}

