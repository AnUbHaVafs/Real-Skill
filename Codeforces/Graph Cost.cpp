#include<bits/stdc++.h>
using namespace std;

int minDistance(vector<long long> &dist, vector<bool> &sptSet, long long V)
{

    // Initialize min value
    long long min = INT_MAX, min_index;

    for (long long v = 0; v < V; v++)
        if (sptSet[v] == false && dist[v] <= min)
            min = dist[v], min_index = v;

    return min_index;
}
void dijkstra(vector<vector<long long>> &graph, long long src)
{
    long long V = graph.size();
    vector<long long> dist(V,INT_MAX); // The output array.  dist[i] will hold the
                                // shortest
    // distance from src to i

    vector<bool> sptSet(V, false);
    // sptSet[i] will be true if vertex i is
    // included in shortest
    // path tree or shortest distance from src to i is
    // finalized

    // Initialize all distances as INFINITE and stpSet[] as
    // false
    for (long long i = 0; i < V; i++)
        dist[i] = INT_MAX, sptSet[i] = false;

    // Distance of source vertex from itself is always 0
    dist[src] = 0;

    // Find shortest path for all vertices
    for (long long count = 0; count < V - 1; count++)
    {
        // Pick the minimum distance vertex from the set of
        // vertices not yet processed. u is always equal to
        // src in the first iteration.
        long long u = minDistance(dist, sptSet, V);

        // Mark the picked vertex as processed
        sptSet[u] = true;

        // Update dist value of the adjacent vertices of the
        // picked vertex.
        for (long long v = 0; v < V; v++)

            // Update dist[v] only if is not in sptSet,
            // there is an edge from u to v, and total
            // weight of path from src to  v through u is
            // smaller than current value of dist[v]
            if (!sptSet[v] && graph[u][v] && dist[u] != INT_MAX && dist[u] + graph[u][v] < dist[v])
                dist[v] = dist[u] + graph[u][v];
    }

    // print the constructed distance array
    // printSolution(dist,V);
    cout << dist[V - 1] << endl;
}

int main(){
    int tt;
    cin>>tt;
    while(tt--){
        long long n;
        cin>>n;
        vector<long long>arr(n);
        for(int i=0;i<n;i++)cin>>arr[i];
        vector<vector<long long>>graph(n,vector<long long>(n,0));
        for(long long i=0;i<n;i++){
            for(long long j=0;j<n;j++){
                graph[i][j]= abs(j-i)*max(arr[i],arr[j]);
            }
        }
        dijkstra(graph, 0);
    }
    return 0;
}