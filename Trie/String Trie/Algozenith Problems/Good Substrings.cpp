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

// Find no of distint substrs of a S = no. of nodes in trie build on every index of prefix of s.
// For ex: S = abcab;
// Build trie for each index of s as prefx.
// i=0: a, ab, abc, abca, abcab;
// i=1: b, bc, bca, bcab;
// i=2: c, ca, cab;
// i=3: a, ab;
// i=4: b; 
// above all represents all substrs of a string s start on every index and build till end for each i<=j<n.
// push all the above nodes i=0,i=1,i=2,...in trie and then those who have same prefix the path would be common until distinction so they would be cnted only once
// Dictinct Idea of a Trie
// Henceno of nodes in a trie == no. of dist substrs ending at each node = dist subtrs of a s = answer

struct node{
    int child[26];
    int is_bad;
    node(){
        memset(child,-1,sizeof(child));
        is_bad = 0;
    }
};

// node nodes[100100]; // sum of len of the all the substrs.
string bin;
int k;

struct trie{
    vector<node> nodes;
    int ans = 0;

    trie(){
        node rootnode;
        // fill for root node
        nodes.push_back(rootnode);
    }

    void insert(string s){
        int curr_node_idx = 0; // root node
        for(int i=0; i<s.length(); i++){
            if(nodes[curr_node_idx].child[s[i]-'a']==-1){
                node newnode;
                // change the new node if needed
                newnode.is_bad = bin[s[i]-'a']-'0' ? 0 : 1;
                nodes.push_back(newnode);
                // point karao curr node ko child node pr
                nodes[curr_node_idx].child[s[i]-'a'] = nodes.size()-1; // last ele index
            }
            // move the pointer to last char
            curr_node_idx = nodes[curr_node_idx].child[s[i]-'a'];
        }
        // end of the string
    }

    int get_valid_nodes_count(int idx, int bad){
        int cnt = 0;
        for(int i=0;i<26;i++){
            int chIdx = nodes[idx].child[i];
            if(chIdx==-1)continue;
            if(nodes[chIdx].is_bad + bad <= k){
                cnt += (1 + get_valid_nodes_count(chIdx, bad+(nodes[chIdx].is_bad)));
            }
        }
        return cnt;
    }
};

void solve()
{
    string s;    
    cin>>s;    
    cin>>bin;
    cin>>k;

    trie t;
    for(int i=0; i<s.length(); i++){
        t.insert(s.substr(i));
    }
    cout<<t.get_valid_nodes_count(0,0)<<endl; // __  - 1 // is for root node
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