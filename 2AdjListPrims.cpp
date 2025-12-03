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
    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    void primMST(int start) {
        vector<int> key(V, INT_MAX);
        vector<int> parent(V, -1);
        vector<bool> inMST(V, false);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        key[start] = 0;
        pq.push({0, start});
        while(!pq.empty()) {
            int u = pq.top().second;
            pq.pop();
            if(inMST[u]) continue;
            inMST[u] = true;
            for(auto &edge : adj[u]) {
                int v = edge.first;
                int w = edge.second;
                if(!inMST[v] && w < key[v]) {
                    key[v] = w;
                    pq.push({key[v], v});
                    parent[v] = u;
                }
            }
        }
        int total = 0;
        cout << "Edges in Minimum Spanning Tree:\n";
        for(int i = 0; i < V; i++) {
            if(parent[i] != -1) {
                cout << parent[i] << " - " << i << " (Weight: " << key[i] << ")\n";
                total += key[i];
            }
        }
        cout << "Total Weight of MST = " << total << endl;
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
        g.addEdge(u, v, w);
    }
    int start;
    cout << "Enter starting vertex: ";
    cin >> start;
    g.primMST(start);
    return 0;
}

