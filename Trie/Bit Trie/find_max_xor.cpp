#include <bits/stdc++.h>
using namespace std;

/*
    max XOR pair (i,j) in arr[].
    1. insert all eles in trie.
    2. find max xor this arr[i] by going in oppo dirn (ans == 0 in oppo dirn).
    3. Store the number, index at leaf node to get the corresponding number or index.
    find max xor val for arr[i] using trie by going to opposite dirns.
*/

struct Node{
    Node* child[2];
    int cnt = 0;
    Node(){
        child[0] = nullptr;
        child[1] = nullptr;
    }
};

struct Trie{
    Node* root;
    Trie() {
        root = new Node();
    }
    void insert(int n) {
        Node* curr = root;
        for(int i=30;i >= 0;i--){ // 20 will be sufficient
            int x = (n & (1LL<<i))?1:0;
            if(!curr->child[x]) {
                curr->child[x] = new Node();
            }
            curr = curr->child[x];
            curr->cnt++;
        }
    }
    int findMaxXOR(int n) {
        Node* curr = root;
        int ans = 0;
        for(int i = 30; i >= 0; i--){
            int x = (n & (1LL<<i)) ? 1 : 0;
            if(curr->child[1-x] && curr->child[1-x]->cnt > 0) {
                ans |= (1LL<<i);
                curr = curr->child[1-x];
            }
            else {
                curr = curr->child[x];
            }
        }
        return ans;
    }
};

int findMaxXOR(vector<int>& arr) {
    Trie trie;
    int maxResult = 0;
    for (int num : arr) {
        trie.insert(num);
    }
    for (int num : arr) {
        maxResult = max(maxResult, trie.findMaxXOR(num));
    }
    return maxResult;
}

int main() {
    vector<int> arr = {3, 10, 5, 25, 2, 8};
    cout << "Maximum XOR pair value: " << findMaxXOR(arr) << endl;
    return 0;
}

