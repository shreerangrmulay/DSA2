#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Graph {
    int V;
    vector<pair<int, pair<int,int>>> edges; 
public:
    Graph(int v) {
        V = v;
    }
    void addEdge(int u, int v, int w) {
        edges.push_back({w, {u, v}});
    }
    int findParent(int node, vector<int> &parent) {
        if(parent[node] == node)
            return node;
        return parent[node] = findParent(parent[node], parent);
    }
    void unionSet(int u, int v, vector<int> &parent, vector<int> &rank) {
        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);
        if(rootU != rootV) {
            if(rank[rootU] < rank[rootV])
                parent[rootU] = rootV;
            else if(rank[rootU] > rank[rootV])
                parent[rootV] = rootU;
            else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
        }
    }
    void kruskalMST() {
        sort(edges.begin(), edges.end());
        vector<int> parent(V);
        vector<int> rank(V, 0);
        for(int i = 0; i < V; i++)
            parent[i] = i;
        vector<pair<int, pair<int,int>>> result;
        int totalWeight = 0;
        for(auto &edge : edges) {
            int w = edge.first;
            int u = edge.second.first;
            int v = edge.second.second;
            int rootU = findParent(u, parent);
            int rootV = findParent(v, parent);
            if(rootU != rootV) {
                result.push_back({w, {u, v}});
                totalWeight += w;
                unionSet(u, v, parent, rank);
            }
        }
        cout << "\nEdges in Minimum Spanning Tree:\n";
        for(auto &edge : result)
            cout << edge.second.first << " - " << edge.second.second << " (Weight: " << edge.first << ")\n";
        cout << "Total Weight of MST = " << totalWeight << endl;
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
    g.kruskalMST();
    return 0;
}
