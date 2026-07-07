#include <bits/stdc++.h>
using namespace std;

// TC=O(ElogE)
// SC=O(V+E) - to create adj graph
class DisjointSet
{
    vector<int> rank, parent, size;

    public:
    DisjointSet(int n)
    {
        rank.resize(n + 1, 0); // depth initially=0
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++)
        {
            parent[i] = i;
            size[i] = 1; // size: no. of nodes in a component
        }
    }

    int findUPar(int node)
    {
        if (node == parent[node])
            return node;
        // path compression
        return parent[node] = findUPar(parent[node]);
    }

    void unionByRank(int u, int v)
    {
        int nodeU = findUPar(u);
        int nodeV = findUPar(v);
        int bothBelongsToSame = nodeU==nodeV;
        if (bothBelongsToSame)return;
        if (rank[nodeV] < rank[nodeU])unionByRank(v,u);
        else if (rank[nodeU] == rank[nodeV]){
            parent[nodeU] = nodeV;
            rank[nodeV]++;
        }
        else  parent[nodeU] = nodeV;
    }

    void unionBySize(int u, int v)
    {
        int nodeU = findUPar(u);
        int nodeV = findUPar(v);
        int bothBelongsToSame = nodeU==nodeV;
        if (bothBelongsToSame)return;
        if(size[nodeU]>size[nodeV])unionBySize(v,u);
        else{
            parent[nodeU] = nodeV;
            size[nodeV] += size[nodeU];
        }
    }
};
class Solution
{
public:
    int spanningTree(int V, vector<vector<int>> adj[])
    {
        // 1 - 2 wt = 5
        /// 1 - > (2, 5)
        // 2 -> (1, 5)

        // 5, 1, 2
        // 5, 2, 1
        vector<pair<int, pair<int, int>>> edges; // {wt,u,v}
        for (int i = 0; i < V; i++)
        {
            for (auto it : adj[i])
            {
                int adjNode = it[0];
                int wt = it[1];
                int node = i;

                edges.push_back({wt, {node, adjNode}}); // {wt,u,v}
            }
        }
        DisjointSet ds(V);
        sort(edges.begin(), edges.end());
        int mstWt = 0;
        for (auto it : edges)
        {
            int wt = it.first;
            int u = it.second.first;
            int v = it.second.second;

            if (ds.findUPar(u) != ds.findUPar(v))
            {
                mstWt += wt;
                ds.unionBySize(u, v);
                // cout<<u<<v<<endl; --> MST edges
            }
        }

        return mstWt;
    }
};

int main()
{

    int V = 5;
    // only edges {node1, node2, w}
    vector<vector<int>> edges = {{0, 1, 2}, {0, 2, 1}, {1, 2, 1}, {2, 3, 2}, {3, 4, 1}, {4, 2, 2}}; 
    // adj list (graph) {u->{v,w}} - undirected
    vector<vector<int>> adj[V]; 
    for (auto it : edges)
    {
        vector<int> tmp(2);
        tmp[0] = it[1];
        tmp[1] = it[2];
        adj[it[0]].push_back(tmp);

        tmp[0] = it[0];
        tmp[1] = it[2];
        adj[it[1]].push_back(tmp);
    }

    Solution obj;
    int mstWt = obj.spanningTree(V, adj);
    cout << "The sum of all the edge weights: " << mstWt << endl;
    return 0;
}