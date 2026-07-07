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

vector<int> res; // Morris Order traversal stored in res
void morrisInorderOrderTraversal(Node *root){ // Default: left->root-right
    Node* curr = root;

    while(curr!=NULL){ //until it reached RightMost Node as NULL means inorder traversal is completed
        if(curr->left!=NULL){
            Node* temp = curr->left;
            while(temp->right!=curr && temp->right!=NULL){
                temp = temp->right;
            }

            // marking link: Active
            if(temp->right==curr){
                // means left child (subtree) already explored/traversed // process this curr and go to right
                // also break this link to ensure tree reamins same
                temp->right = NULL;
                res.push_back(curr->val);
                curr = curr->right;
            }
            // marking link: InActive
            else{
                temp->right = curr;
                // exploring left child
                curr = curr->left;
            }
        }
        else{
            res.push_back(curr->val);
            curr = curr->right;
        }
    }
}

void morrisPostorderTraversal(Node *root){ // left->right->root
    Node* curr = root;

    while(curr != NULL){

        if(curr->right != NULL){   // CHANGED (was left)
            Node* temp = curr->right;

            while(temp->left != curr && temp->left != NULL){ // CHANGED
                temp = temp->left;
            }

            if(temp->left == curr){   // CHANGED
                temp->left = NULL;
                curr = curr->left;    // CHANGED
            }
            else{
                res.push_back(curr->val);   // MOVED here
                temp->left = curr;
                curr = curr->right;   // CHANGED
            }
        }
        else{
            res.push_back(curr->val);  // MOVED here
            curr = curr->left;         // CHANGED
        }
    }

    reverse(res.begin(), res.end());   // FINAL STEP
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