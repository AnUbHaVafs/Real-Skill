
#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

struct TreeNode {
    int data;
    TreeNode*left;
    TreeNode*right;
    TreeNode(int x) {
        this->data = x;
        this->left = nullptr;
        this->right = nullptr;
    }
};

using pii = pair<int,int>;
#define pb push_back
#define f first
#define s second
int MAXN = 1e9;


class Solution {
public:
    // main
    pair<int, int> shortestRangeBST(TreeNode *root) {
        unordered_map<int, vector<int>> lists;
        queue<pair<TreeNode*, int>> q;
        q.push({root,0});

        while(!q.empty()){
            auto node = q.front(); q.pop();
            lists[node.s].pb(node.f->data);
            if(node.f->left)q.push({node.f->left, node.s+1});
            if(node.f->right)q.push({node.f->right, node.s+1});
        }

        int ans = MAXN;
        pii range = {-MAXN, MAXN};
        multiset<array<int,2>> s;
        int k = lists.size();
        vector<int> ptr(k,1);
        for(int i=0; i<k; i++){
            s.insert({lists[i][0], i});
        }

        while(1){
            auto x = *s.begin(), y = *s.rbegin();
            if(ans>y[0]-x[0]){
                ans = y[0] - x[0];
                range = {x[0], y[0]};
            }
            else if(ans == y[0]-x[0]){
                range = min(range, {x[0],y[0]});
            }
            if(ptr[x[1]] == lists[x[1]].size())break;

            s.erase(s.find(x));
            s.insert({lists[x[1]][ptr[x[1]]], x[1]});
            ptr[x[1]]++;
        }

        return range;
    }
};

TreeNode *deserialize(string data) {
    if (data.size() == 0)
        return nullptr;
    vector<string> dat;
    string t;
    for (auto c : data)
    {
        if (c == ',')
        {
            dat.push_back(t);
            t.clear();
        }
        else
            t.push_back(c);
    }
    dat.push_back(t);
    int i = 0;
    queue<TreeNode *> q;
    TreeNode *root = new TreeNode(stoll(dat[0]));
    q.push(root);
    auto cur = root;
    i++;
    while (!q.empty())
    {
        auto x = q.front();
        q.pop();
        if (dat[i] != "x")
        {
            x->left = new TreeNode(stoll(dat[i]));
            q.push(x->left);
        }
        i++;
        if (dat[i] != "x")
        {
            x->right = new TreeNode(stoll(dat[i]));
            q.push(x->right);
        }
        i++;
    }
    return root;
}

void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    auto root = deserialize(s);
    Solution sol;
    auto ans = sol.shortestRangeBST(root);
    cout << ans.first << " " << ans.second << endl;
}
int main() {
    ios_base :: sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(nullptr);

#ifdef Mastermind_
    freopen("input.txt", "r", stdin); \
    freopen("output.txt", "w", stdout);
#endif
    int t = 1;
    // int i = 1;
    cin >> t;
    while (t--) {
        // cout << "Case #" << i << ": ";
        solve();
        // i++;
    }
    return 0;
}
