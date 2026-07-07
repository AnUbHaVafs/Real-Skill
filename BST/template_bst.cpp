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

struct Node {
    int val;
    Node *left, *right;
    Node(int x) : val(x), left(NULL), right(NULL) {}
};

bool isBstUtil(Node* root, long long minVal, long long maxVal) {
    if(root == NULL) return true;
    if(root->val <= minVal || root->val >= maxVal) return false;
    return isBstUtil(root->left, minVal, root->val) && isBstUtil(root->right, root->val, maxVal);
}

bool isBst(Node* root) {
    //Complete the function
    return isBstUtil(root, LLONG_MIN, LLONG_MAX);
}

void mirrorTree(Node *curr){
    if(curr==NULL)return;

    swap(curr->left, curr->right);

    mirrorTree(curr->left);
    mirrorTree(curr->right);
}

Node* getMirrorTree(Node* root) {
    //Complete the function
    mirrorTree(root);
    return root;
}


// For both BST & BBST (only tc and sc differs)
Node *getLCANode(Node* root, int n1, int n2)
{
    // Using BST property: if both values are smaller go left, if both greater go right,
    // otherwise current node is the LCA.
    while (root) {
        if (n1 < root->val && n2 < root->val) root = root->left;
        else if (n1 > root->val && n2 > root->val) root = root->right;
        else return root;
    }
    return NULL;
}


void solve()
{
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