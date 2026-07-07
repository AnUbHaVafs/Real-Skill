#include <bits/stdc++.h>
using namespace std;

struct node
{
    int to, weight;
};

// 0-1 bfs 
// TC = O(V+E)
bool zeroOneBFS(int src, vector<vector<node>>edges, int &V, int threshold, int target, int k)
{

    int dist[V];
    for (int i = 0; i < V; i++)
        dist[i] = 1e9;

    deque<int> Q;
    dist[src] = 0;
    Q.push_back(src);
    while (!Q.empty())
    {
        int v = Q.front();
        Q.pop_front();

        for (int i = 0; i < edges[v].size(); i++)
        {
            int cost = (edges[v][i].weight > threshold);
            if (dist[edges[v][i].to] > dist[v] + cost)
            {
                dist[edges[v][i].to] = dist[v] + cost;
                if (cost==0)
                    Q.push_front(edges[v][i].to);
                else
                    Q.push_back(edges[v][i].to);
            }
        }
    }
    return dist[target]<=k;    
}

void addEdge(int u, int v, int wt, vector<vector<node>>&edges)
{
    edges[u].push_back({v, wt});
    edges[v].push_back({u, wt});
}

int main()
{
    int V,E;
    cin>>V>>E;
    vector<vector<node>>edges(V);
    while(E--){
        int u,v,w;
        cin>>u>>v>>w;
        addEdge(u,v,w,edges);
    }
    int src, target, k;
    cin>>src>>target>>k;

    int lo=0, hi=1e9, ans = -1;
    while(lo<=hi){
        int mid = lo + (hi-lo)/2;
        bool check = zeroOneBFS(src, edges, V, mid, target, k);
        if(check){
            hi = mid-1;
            ans = mid;
        }
        else lo = mid+1;
    }
    cout<<ans<<endl;
    return 0;
}
