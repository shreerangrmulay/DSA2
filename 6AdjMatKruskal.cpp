#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;
public:
    Graph(int v) {
        V = v;
        adj.resize(V, vector<int>(V, 0));
    }

    void addEdge(int u, int v, int w) {
        adj[u][v] = w;
        adj[v][u] = w;
    }

    int findParent(int node, vector<int> &parent) {
        if (parent[node] == node)
            return node;
        return parent[node] = findParent(parent[node], parent);
    }

    void unionSet(int u, int v, vector<int> &parent, vector<int> &rank) {
        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);
        if (rootU != rootV) {
            if (rank[rootU] < rank[rootV])
                parent[rootU] = rootV;
            else if (rank[rootU] > rank[rootV])
                parent[rootV] = rootU;
            else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
        }
    }

    void kruskalMST() {
        vector<pair<int, pair<int, int>>> edges;
        for (int i = 0; i < V; i++) {
            for (int j = i + 1; j < V; j++) {
                if (adj[i][j] != 0)
                    edges.push_back({adj[i][j], {i, j}});
            }
        }

        sort(edges.begin(), edges.end());
        vector<int> parent(V), rank(V, 0);
        for (int i = 0; i < V; i++)
            parent[i] = i;

        int totalWeight = 0;
        vector<pair<int, pair<int, int>>> result;

        for (auto &edge : edges) {
            int w = edge.first;
            int u = edge.second.first;
            int v = edge.second.second;

            int rootU = findParent(u, parent);
            int rootV = findParent(v, parent);

            if (rootU != rootV) {
                result.push_back({w, {u, v}});
                totalWeight += w;
                unionSet(u, v, parent, rank);
            }
        }

        cout << "\nEdges in Minimum Spanning Tree:\n";
        for (auto &edge : result)
            cout << edge.second.first << " - " << edge.second.second << " (Weight: " << edge.first << ")\n";

        cout << "Total Weight of MST = " << totalWeight << endl;
    }

    void displayMatrix() {
        cout << "\nAdjacency Matrix:\n";
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++)
                cout << adj[i][j] << " ";
            cout << endl;
        }
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;
    cout << "Enter edges (u v w):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    g.displayMatrix();
    g.kruskalMST();
    return 0;
}
