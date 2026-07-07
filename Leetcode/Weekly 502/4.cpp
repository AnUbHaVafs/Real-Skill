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

// Given set of strings as usual to buidl trie on
// Find: no of strings with proper prefixes given as p1,p2,p3...
// For ex: for Query->q1="ab" ans will not include ab string from givne strign sincewe are considering properprefixes therefore excludes those strings ending at given preifex
// 2 ways-> 1. reach prefix end node + dfs to count on end_words at each node
//          2. Store prefix info on travelling node: for a given node it will tell how many strings with that proper prefix exists inside it's subtree

struct node{
    int child[10];
    int prefix_count; // proper_prefixes cnt at each node
    int end_count; // dfs-logic
    node(){
        memset(child,-1,sizeof(child));
        prefix_count = end_count = 0;
    }
};

struct trie{
    vector<node> nodes; // sum of len of the all the substrs.

    trie(){
        node rootnode;
        // fill for root node
        nodes.push_back(rootnode);
    }

    void insert(string s){
        int curr_node_idx = 0; // root node
        for(int i=0; i<s.length(); i++){
            if(nodes[curr_node_idx].child[s[i]-'0']==-1){
                node newnode;
                // change the new node if needed
                nodes.push_back(newnode);
                // point karao curr node ko child node pr
                nodes[curr_node_idx].child[s[i]-'0'] = nodes.size()-1; // last ele index
            }
            // move the pointer to last char
            nodes[curr_node_idx].prefix_count++;
            curr_node_idx = nodes[curr_node_idx].child[s[i]-'0'];
        }
        // end of the string
        nodes[curr_node_idx].end_count++;
    }

    int query(string s){
        int curr_node_idx = 0; // root node
        for(int i=0; i<s.length(); i++){
            if(nodes[curr_node_idx].child[s[i]-'0']==-1){
                // don't create on-demand node// bc ans = 0 incase node doesn't found
                // cout<<0<<endl;
                return 0;
            }
            // move the pointer to last char
            nodes[curr_node_idx].prefix_count++;
            curr_node_idx = nodes[curr_node_idx].child[s[i]-'0'];
        }
        // end of the string
        // cout<<nodes[curr_node_idx].prefix_count<<" "<<nodes[curr_node_idx].end_count<<endl;
        return nodes[curr_node_idx].prefix_count;
        // # of strings with this proper prefix && # of strings ending at exactly this node prefix
        // # of strings that has this prefix & # of strings with exactly this prefix
    }
};

string getSubstr(string &s, int i, int j) {
    int len = i - j + 1;
    return s.substr(j, len);
}

void solve()
{
    int n;
    cin>>n;
    string s;
    int arr[n];
    int res[n];
    memset(res,0,sizeof(res));
    for(int i=0;i<n;i++){
        cin>>arr[i];
        s+=to_string(arr[i]);
    }
    trie t;
    int ans = 1e9;
    for(int i=0; i<n; i++){
        // cout<<"i :"<<i<<endl;
        for(int j=i; j>=0; j--){
            string ss = getSubstr(s,i,j);
            // cout<<ss<<endl;
            if(t.query(ss)==0){
                res[i] = (i-j+1);
                ans = min(ans, res[i]);
                t.insert(ss);
                continue;
            }
        }
    }
    cout<<ans<<endl;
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