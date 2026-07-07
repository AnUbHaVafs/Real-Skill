#include <bits/stdc++.h>

using namespace std;

struct Node {
    int val;
    Node *left, *right;
    Node(int x) : val(x), left(NULL), right(NULL) {}
};

vector<vector<int>> getLevelorderTraversal(Node* root) {
   vector<vector<int>> ans;
   if(!root) return ans;
   queue<Node*> q;
   q.push(root);
   while(!q.empty()){
       int sz = q.size();
       vector<int> v;
       while(sz--){
           Node * temp = q.front();
           v.push_back(temp->val);
           q.pop();
           if(temp->left) q.push(temp->left);
           if(temp->right) q.push(temp->right);
       }
       ans.push_back(v);
   }
   return ans;
}

vector<vector<int>> getZigzagLevelorderTraversal(Node* root) {
   queue<Node*>q;
   vector<vector<int>>ans;
   if(root==NULL)
   {
       return ans;
   }
   q.push(root);
   int level = 0;
   while(!q.empty())
   {
       vector<int>v;
       int sz = q.size();
       while(sz--)
       {
           if(q.front()->left!=0)
           {
               q.push(q.front()->left);
           }
           if(q.front()->right!=0)
           {
               q.push(q.front()->right);
           }
           v.push_back(q.front()->val);
           q.pop();
       }
       if(level%2)
       {
           reverse(v.begin(),v.end());
       }
       ans.push_back(v);
       level++;
   }
   return ans;
} 

vector<vector<int>> verticalTraversal(Node* root) {
    map<int, vector<pair<int, int>>> mpr;
    queue<pair<Node*, pair<int, int>>> q;
    q.push(make_pair(root, make_pair(0, 0)));

    while (!q.empty()) {
        auto itr = q.front();
        q.pop();

        int hlev = itr.second.first, vlev = itr.second.second;
        if (itr.first != NULL) {
            mpr[hlev].push_back(make_pair(vlev, itr.first->val));
            q.push(make_pair(itr.first->left, make_pair(hlev - 1, vlev + 1)));
            q.push(make_pair(itr.first->right, make_pair(hlev + 1, vlev + 1)));
        }
    }

    vector<vector<int>> ans;
    for (auto itr = mpr.begin(); itr != mpr.end(); itr++) {
        vector<int> temp;
        sort(itr->second.begin(), itr->second.end());
        for (int i = 0; i < itr->second.size(); i++) {
            temp.push_back(itr->second[i].second);
        }
        ans.push_back(temp);
    }

    return ans;
}

vector<vector<int>> getDiagonalLevelorderTraversal(Node* root) {
  // diag order -> {rowLevel, Node}
  vector<vector<int>> res;
  if(!root)return res;

  map<int, vector<pair<int,int>>> mp;
  queue<pair<Node*, pair<int,int>>> q;

  q.push({root,{0,0}});

  while(!q.empty()){
    auto node = q.front();
    q.pop();
    
    if(node.first){
        mp[node.second.first].push_back({node.second.second, node.first->val});
        q.push({node.first->left, {node.second.first+1, node.second.second+1}});
        q.push({node.first->right, {node.second.first+0, node.second.second+1}});
    }
  }

  for(auto it=mp.begin(); it!=mp.end(); it++){
    int diagOrdId = it->first;
    vector<int> diagOrder;
    sort(it->second.begin(), it->second.end());

    for(auto itr: it->second){
        diagOrder.push_back(itr.second);
    }
    res.push_back(diagOrder);
    diagOrder.clear();
  }
  return res;
}