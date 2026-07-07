#include <bits/stdc++.h>
using namespace std;

#define ll int64_t
#define endl '\n'

struct Node {
    int data;
    Node* left;
    Node* right;
    Node(int x): data(x), left(nullptr), right(nullptr) {};
};
vector<int> ans;

// PB: Given a binary tree, a target node with value tar present in the binary tree, and an integer value k, 
// find all the nodes that are at distance k from the given tar node.

// Soln: use d (extra param): as info for -> whether we found targt node or not.
//
// [In-dp()In subtree]
// 1. a. d==0 -> keep eploring tar node not founf
//    b. d>0 -> we are exploring the subtree of Target Node (d+1 every rec call) and (check for d==k) and pruning for (d>k).
//
// [Out-In-dp + Out-Out-dp()In subtree]
// 2. a. dfs()==0 -> either targ node is not found inside this node-rooted tree OR no use of eploring anymre left or rightr dince ancestor has already found at dis==k and no need to explore now any ansector or any chld or its' ancestor
//    b. dfs()>0 -> shows at how much dist tar node ios presemt from caller node use that info to explore in other child.
//

int dfs(Node* node, int tar, int k, int d){
    if(node==nullptr || d>k)return 0;
    if(d==k){
        ans.push_back(node->data);
        return 0;
    }
    if(node->data==tar){
        dfs(node->left,tar,k,1);
        dfs(node->right,tar,k,1);
        return 1;
    }
    int left, right;
    if(d==0){
        left = dfs(node->left,tar,k,0);
        right = dfs(node->right,tar,k,0);
    }
    else if(d>0){
        left = dfs(node->left,tar,k,d+1);
        right = dfs(node->right,tar,k,d+1);
    }
    if(left==k || right==k){
        ans.push_back(node->data);
        return 0;
    }
    if(left>0){
        dfs(node->right,tar,k,left+1);
        return left+1;
    }
    if(right>0){
        dfs(node->left,tar,k,right+1);
        return right+1;
    }    
    return 0;
}

vector <int> KDistanceNodes(Node* root, int k, int tar) {
    ans.clear();
    if(k==0)return {tar};
    dfs(root, tar, k, 0);
    sort(ans.begin(), ans.end());
    return ans;
}

Node *deserialize(string data)
{
    if (data.size() == 0)
        return nullptr;
    // cout << data << endl;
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
    queue<Node *> q;
    auto root = new Node(stoll(dat[0]));
    q.push(root);
    auto cur = root;
    i++;
    while (!q.empty())
    {
        auto x = q.front();
        q.pop();
        if (dat[i] != "x")
        {
            x->left = new Node(stoll(dat[i]));
            q.push(x->left);
        }
        i++;
        if (dat[i] != "x")
        {
            x->right = new Node(stoll(dat[i]));
            q.push(x->right);
        }
        i++;
    }
    return root;
}
void solve() {
    int n, k, tar;
    cin >> n >> k >> tar;
    string s;
    cin >> s;
    auto root = deserialize(s);
    auto ans = KDistanceNodes(root, k, tar);
    for (auto x : ans)cout << x << " ";
    cout << endl;
}
int main() {
    ios_base :: sync_with_stdio(0);
    cin.tie(nullptr); cout.tie(nullptr);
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

