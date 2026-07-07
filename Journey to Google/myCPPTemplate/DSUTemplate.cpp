#include<bits/stdc++.h>
using namespace std;

void makeSet(vector<int> &parent)
{
    for (int i = 0; i < parent.size(); i++)
    {
        parent[i] = i;
    }
}

int findParent(int node, vector<int> &parent)
{
    if (node == parent[node])
        return node;
    return parent[node] = findParent(parent[node], parent);
}

void Union(int a, int b, vector<int> &parent, vector<int> &depth)
{
    int u = findParent(a, parent);
    int v = findParent(b, parent);
    if (u != v)
    {
        if (depth[u] <= depth[v])
        {
            swap(u, v);
        }
        parent[v] = u;
        if (depth[u] == depth[v])
        {
            depth[u]++;
        }
    }
}