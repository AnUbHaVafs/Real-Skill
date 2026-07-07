// un_coder
#include <bits/stdc++.h>
typedef long long ll;
#define all(a) a.begin(), a.end()
#define MOD 1000000007
#define inf 1e18
#define ff first
#define ss second
using namespace std;
void solve();
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);

#ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("error.txt", "w", stderr);
    freopen("output.txt", "w", stdout);
#endif

    ll t = 1;
    // cin>>t;
    while (t--)
    {
        solve();
        cout << "\n";
    }
    cerr << "time taken : " << (float)clock() / CLOCKS_PER_SEC << " secs" << endl;
    return 0;
}
struct node
{
    int cnt;
    node *child[26];
    multiset<string> wend;
    node()
    {
        wend.clear();
        cnt = 0;
        for (int i = 0; i < 26; i++)
            child[i] = NULL;
    }
};
struct trie
{
    node *root;
    trie()
    {
        root = new node;
    }
    void insert(string s)
    {
        node *cur = root;
        for (auto c : s)
        {
            if (cur->child[c - 'a'] == NULL)
                cur->child[c - 'a'] = new node;
            cur = cur->child[c - 'a'];
            cur->cnt++;
            cur->wend.insert(s);
        }
    }
    void query(string s, int k)
    {
        node *cur = root;
        for (int i = 0; i < s.length(); i++)
        {
            char c = s[i];
            if (cur->child[c - 'a'] == NULL)
            {
                while (i < s.length())
                {
                    cout << '\n';
                    i++;
                }
                continue;
            }
            cur = cur->child[c - 'a'];
            if (cur->wend.size() > 0)
            {
                auto it = cur->wend.begin();
                for (int j = 0; j < k; j++)
                {
                    if (it != cur->wend.end())
                    {
                        cout << (*it) << " ";
                        it++;
                    }
                    else
                        break;
                }
            }
            cout << '\n';
        }
    }
};
void solve()
{
    int n, mlen, q;
    cin >> n >> mlen >> q;
    trie t;
    for (int i = 0; i < n; i++)
    {
        int len;
        string s;
        cin >> len >> s;
        t.insert(s);
    }
    while (q--)
    {
        int len, k;
        string s;
        cin >> len >> s >> k;
        t.query(s, k);
    }
}

