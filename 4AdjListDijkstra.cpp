#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

class Graph {
    int V;
    vector<pair<int,int>> *adj;
public:
    Graph(int v) {
        V = v;
        adj = new vector<pair<int,int>>[v];
    }
    void addEdge(int u, int v, int w, bool directed=false) {
        adj[u].push_back({v, w});
        if(!directed)
            adj[v].push_back({u, w});
    }
    void dijkstra(int start, int end) {
        vector<int> dist(V, INT_MAX);
        dist[start] = 0;
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        pq.push({0, start});
        while(!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();
            if(d > dist[u]) continue;
            for(auto &edge : adj[u]) {
                int v = edge.first;
                int w = edge.second;
                if(dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push({dist[v], v});
                }
            }
        }
        if(dist[end] == INT_MAX)
            cout << "No path exists between " << start << " and " << end << endl;
        else
            cout << "Shortest distance from " << start << " to " << end << " = " << dist[end] << endl;
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    cout << "Enter number of edges: ";
    cin >> E;
    Graph g(V);
    cout << "Enter edges (u v w):\n";
    for(int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g.addEdge(u, v, w, false); 
    }
    int start, end;
    cout << "Enter source vertex: ";
    cin >> start;
    cout << "Enter destination vertex: ";
    cin >> end;
    g.dijkstra(start, end);
    return 0;
}
