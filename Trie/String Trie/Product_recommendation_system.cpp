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
    int child[26];
    int prefix_count; // proper_prefixes cnt at each node
    int end_count; // dfs-logic
    vector<int> matchings;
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

    void insert(string s, int s_id){
        int curr_node_idx = 0; // root node
        for(int i=0; i<s.length(); i++){
            if(nodes[curr_node_idx].child[s[i]-'a']==-1){
                node newnode;
                nodes.push_back(newnode);
                nodes[curr_node_idx].child[s[i]-'a'] = nodes.size()-1; 
            }
            // move the pointer to last char
            nodes[curr_node_idx].prefix_count++;
            if(nodes[curr_node_idx].matchings.size()<3){ // limit
                nodes[curr_node_idx].matchings.pb(s_id);
            }
            curr_node_idx = nodes[curr_node_idx].child[s[i]-'a'];
        }
        // end of the string
        nodes[curr_node_idx].end_count++;
        if(nodes[curr_node_idx].matchings.size()<3){ // limit
            nodes[curr_node_idx].matchings.pb(s_id);
        }
    }

    void dfs(int curr_node, string curr_s){
        if(nodes[curr_node].end_count){
            cout << curr_s << endl;
        }
        for(int i=0; i<26; i++){
            if(nodes[curr_node].child[i]!=-1){
                curr_s += char('a'+i);
                dfs(nodes[curr_node].child[i], curr_s);
                curr_s.pop_back();            
            }
        }
    }

    void query(string s, string S[]){
        int curr_node_idx = 0;
        for(int i=0; i<s.length(); i++){
            if(nodes[curr_node_idx].child[s[i]-'a']==-1){
                cout<<0<<endl;
                return;
            }
            curr_node_idx = nodes[curr_node_idx].child[s[i]-'a'];
            for(int s_idx: nodes[curr_node_idx].matchings){
                cout<<S[s_idx]<<" ";
            }
            cout<<endl;
        }
        // 1st way
        // store matchings at each node (maintain top k now - else n^2 each node)
        // 2nd way
        // dfs(curr_node_idx, s); // expensive operation
    }
};

void solve()
{
    int n;
    cin>>n;
    string S[n];
    trie t;
    for(int i=0; i<n; i++){
        string prods;
        cin>>S[i];
    }
    sort(S,S+n);
    for(int i=0; i<n; i++){
        t.insert(S[i], i);
    }
    string word;
    cin >> word;
    t.query(word, S);
    cout<<endl;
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