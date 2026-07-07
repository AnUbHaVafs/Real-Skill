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

struct TrieNode {
    map<char, TrieNode*> children;
    bool isEnd = false;
    vector<string> wend;
};

class Trie {
private:
    TrieNode* root;
    TrieNode* lastChar; 
    
public:
    void dfs(TrieNode* node, string& currentSuffix, vector<string>& results, int K) {
        if (results.size() >= K) return;
        if (node->isEnd) {
            results.push_back(currentSuffix);
        }
        for (auto& pair : node->children) {
            currentSuffix.push_back(pair.first);
            dfs(pair.second, currentSuffix, results, K);
            currentSuffix.pop_back();
            if (results.size() >= K) return;
        }
    }

    Trie() {
        root = new TrieNode();
        lastChar = root;
    }

    void insert(string word, string wordStartsWith="") {
        TrieNode* current = root;
        for (char c : word) {
            if (current->children.find(c) == current->children.end()) {
                current->children[c] = new TrieNode();
            }
            current = current->children[c];
            wordStartsWith+=string("")+c;
            current->wend.push_back(word);
        }
        current->isEnd = true;
    }

    vector<string> getTopKStrings(string prefix, int K) {
        vector<string> results;
        TrieNode* current = root;
        for (char c : prefix) {
            if (current->children.find(c) == current->children.end()) {
                return results; // Prefix not found
            }
            current = current->children[c];
        }
        string suffix;
        dfs(current, suffix, results, K);

        // Prepend the prefix to each suffix to form the full strings
        for (string& s : results) {
            s = prefix + s;
        }

        // Ensure only top K elements are returned (in case K < results.size())
        if (results.size() > K) {
            results.resize(K);
        }
        return results;
    }

    TrieNode* getRoot(){
        return root;
    }

    TrieNode* move(TrieNode* node, char c) {
        if (!node) return nullptr;
        if (node->children.find(c) == node->children.end())
            return nullptr;
        return node->children[c];
    }

};


void solve()
{
    int n,maxLen,Q;
    cin>>n>>maxLen>>Q;
    Trie t;
    for(int i=0; i<n; i++){
        int len; string s;
        cin>>len>>s;
        t.insert(s);
    }
    for(int q = 0; q < Q; q++) {
    int len; string word; int k;
    cin >> len >> word >> k;

    TrieNode* current = t.getRoot();
    string builtPrefix = "";

    for(int i = 0; i < len; i++) {

        builtPrefix += word[i];
        current = t.move(current, word[i]);

        vector<string> res;

        if(current) {
            string suffix = "";
            t.dfs(current, suffix, res, k);

            for(string &s : res)
                s = builtPrefix + s;
        }

        for(auto &v : res)
            cout << v << " ";

        cout << endl;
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