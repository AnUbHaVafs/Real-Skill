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

// Bit trie:
/*
    1. used to store numbers in binary form in tree structure like string trie.
    2. we need to determine the len of bits to consider stroing which depends on msb digit len.
       Therefore, height of bit trie is going to be same for each child unlike string trie of strings of vaired lens.
    3. Whenever you see XOR (max/min) --> Bit trie should pop-up in your mind,
*/

class TrieNode {
public:
    TrieNode* children[2];
    bool isEnd;
    int cnt = 0; //How many strings have this node in it's prefix
    TrieNode() {
        children[0] = children[1] = nullptr;
        isEnd = false;
        
    }
};

class BitTrie {
private:
    TrieNode* root;
public:
    BitTrie() { root = new TrieNode(); }

    void insert(int num) {
        TrieNode* node = root;
        for (int i = 30; i >= 0; --i) {
            int bit = (num >> i) & 1; // if i>=0 use 1LL;
            if (node->children[bit] == nullptr)
                node->children[bit] = new TrieNode();
            node = node->children[bit];
            node->cnt++;
        }
        node->isEnd = true;
    }

    bool search(int num) {
        TrieNode* node = root;
        for (int i = 30; i >= 0; --i) {
            int bit = (num >> i) & 1;
            if (!node->children[bit])
                return false;
            node = node->children[bit];
        }
        return node->isEnd;
    }
    
    void remove(int n) { //will only work if the number is present
        TrieNode* node = root;
        for(int i = 30; i >= 0; i--) {
            int x = (n & (1LL<<i)) ? 1 : 0;
            node = node->children[x];
            node->cnt--;
        }
    }
};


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