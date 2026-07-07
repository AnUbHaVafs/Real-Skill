#include<bits/stdc++.h>
using namespace std;

vector<char> combine(vector<char> v1, vector<char> v2){
    vector<char> node;
    // for(int i=0;i<v1.size();i++)cout<<v1[i]<<" "; cout<<endl;
    // for(int i=0;i<v2.size();i++)cout<<v2[i]<<" "; cout<< endl;
    unordered_map<char,bool>isCharExists;
    for(auto c1:v1){
        isCharExists[c1] = true;
        node.push_back(c1);
    }
    for(auto c2:v2){
        if(!isCharExists[c2]){
            isCharExists[c2] = true;
            node.push_back(c2);
        }
    }
    // for(int i=0;i<node.size();i++)cout<<node[i]<<" ";
    // cout<<endl;
    return node;
}

void build(int v, int tl, int tr, string &s, vector<vector<char>>&t){
    if(tl==tr){
        vector<char> leafNode;
        leafNode.push_back(s[tl]);
        t[v-1]= leafNode;
        return;
    }
    int tm = (tl+tr)/2;
    build(v * 2, tl, tm, s, t);
    build(v*2+1, tm+1, tr, s, t);
    t[v-1]=combine(t[v*2-1],t[v*2+1-1]);
} 

void update(int v, int tl, int tr, int pos, char c1, string &s, vector<vector<char>>&t){
    if(tl==tr){
        vector<char>leafNode;
        leafNode.push_back(c1);
        // cout<<t[v][0]<<endl;
        t[v-1]=leafNode; 
        // cout<<t[v][0]<<endl;
        return;
    }
    else{
        int tm = (tl+tr)/2;
        if(pos <= tm){
            update(2*v,tl, tm, pos, c1, s, t);
        }
        else{
            update(2*v+1,tm+1,tr, pos, c1, s, t);
        }
        t[v-1]=combine(t[v*2-1],t[v*2+1-1]);
        // cout<<"--------"<<endl;
        // for(auto i:t[v*2])cout<<i<<" ";
        // cout<<endl;
        // for(auto i:t[v*2+1])cout<<i<<" ";
        // cout<<endl;
        // for(auto i:t[v])cout<<i<<" ";
        // cout<<endl;
    }
}

vector<char> findDistinctChars(int v, int tl, int tr, int l, int r, string &s, vector<vector<char>>& t){
    if(l>r){
        vector<char>nullNode;
        return nullNode;
    }
    if(l==tl && r==tr){
        // cout<<l<<r<<endl;
        return t[v - 1];
    }
    int tm = (tl+tr)/2;
    vector<char> leftUC = findDistinctChars(v * 2, tl, tm, l, min(r, tm), s, t);
    vector<char> rightUC = findDistinctChars(v * 2 + 1, tm + 1, tr, max(l, tm + 1), r, s, t);
    return combine(leftUC,rightUC);
}



void handleQueries(vector<vector<int>>& queries, string &s, vector<vector<char>> &t){
    int n = s.length();
    for(auto v:queries){
        // cout<<endl;
        // for(int i=0;i<6;i++){
        //     cout<<t[i].size()<<" ";
        // }
        // cout<<endl;
        char queryType = v[0];
        if(queryType==1){
            int pos = v[1];
            char newChar = v[2];
            update(1, 0, n-1, pos-1, newChar, s, t);
        }
        else{
            int l = v[1];
            int r = v[2];
            // cout<<v[2]<<endl;
            // cout<<l-1<<r-1<<endl;
            // vector<char> ans = findDistinctChars(1, 0, n-1, l-1, r-1, s, t);
            // cout<<ans.size()<<endl;
            // for(auto i:ans)cout<<ans[3]<<" ";
            // cout<<endl;
        }
    }
}

int main(){
    string s;
    cin>>s;
    int q;
    cin>>q;
    vector<vector<int>>queries(q,vector<int>(3));
    int n = s.length();
    vector<vector<char>> t(4 * n);
    build(1, 0, n - 1, s, t);
    for(int i=0;i<q;i++){
        int q1;
        cin>>q1;
        if(q1==1){
            int pos;
            cin>>pos;
            char newChar;
            cin>>newChar;
            update(1, 0, n - 1, pos - 1, newChar, s, t);
        }
        else{
            int l, r;
            cin>>l>>r;
            vector<char> ans = findDistinctChars(1, 0, n - 1, l - 1, r - 1, s, t);
            cout << ans.size() << endl;
        }
    }
    // for(int i=0;i<q;i++){
    //     cout << queries[i][0] << queries[i][1] << queries[i][2]<<endl;
    // }

    
    // for(int i=0;i<t.size();i++){
    //     for(auto j:t[i]){
    //         cout<<j<<" ";
    //     }
    //     cout<<endl;
    // }
    // handleQueries(queries,s,t);
    return 0;
}