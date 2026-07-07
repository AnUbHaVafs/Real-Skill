#include <bits/stdc++.h>
using namespace std;

bool dfs(int node, vector<int>&vis, vector<int>&path, vector<vector<int>>&graph){
    vis[node]=true;
    path.push_back(node);
    if(path.size()==vis.size())return true;
    for(auto it:graph[node]){
        if(!vis[it]){
            if (dfs(it, vis, path, graph))return true;
        }
    }
    vis[node]=false;
    path.pop_back();
    return false;
}

int main()
{
    int tt;
    cin >> tt;
    while (tt--)
    {
        int villages;
        cin >> villages;
        vector<int> edges(villages);
        for (int i = 0; i < villages; i++)
        {
            cin >> edges[i];
        }
        vector<vector<int>> graph(villages + 1);
        for (int i = 0; i < villages-1; i++)
        {
            graph[i].push_back(i+1);
        }
        for (int i = 0; i < villages; i++)
        {
            edges[i] == 0 ? graph[i].push_back(villages) : graph[villages].push_back(i);
        }
        vector<int> path;
        vector<int> vis(villages + 1, false);
        bool found=false;
        // for(int i=0;i<=villages;i++){
        //     cout<<i<<"---->"<<" ";
        //     for(auto j:graph[i])cout<<j<<" ";
        //     cout<<endl;
        // }
        for (int i = 0; i < villages + 1; i++)
        {            
            if(dfs(i,vis,path,graph)){
                found=true;                
                break;
            }
            else{
                for(int i=0;i<villages+1;i++){
                    vis[i]=false;
                }
                while(!path.empty())path.pop_back();
            }
        }
        if(found){
            for (int i = 0; i < villages + 1; i++)
            {
                cout << path[i]+1 << " ";
            }
            cout << endl;
        }
        else cout<<-1<<endl;
    }
    return 0;
}