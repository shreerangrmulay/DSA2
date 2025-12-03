#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Graph {
    int V;
    vector<int> *adj;
public:
    Graph(int v) {
        V = v;
        adj = new vector<int>[v];
    }
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    void display() {
        cout << "\nAdjacency List Representation:\n";
        for(int i = 0; i < V; i++) {
            cout << i << " -> ";
            for(auto &node : adj[i])
                cout << node << " ";
            cout << endl;
        }
    }
    void BFS(int start) {
        vector<bool> visited(V, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "\nBFS Traversal: ";
        while(!q.empty()) {
            int u = q.front();
            q.pop();
            cout << u << " ";
            for(auto &v : adj[u]) {
                if(!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }
        cout << endl;
    }
    void DFSUtil(int u, vector<bool> &visited) {
        visited[u] = true;
        cout << u << " ";
        for(auto &v : adj[u]) {
            if(!visited[v])
                DFSUtil(v, visited);
        }
    }
    void DFS(int start) {
        vector<bool> visited(V, false);
        cout << "\nDFS Traversal: ";
        DFSUtil(start, visited);
        cout << endl;
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;
    Graph g(V);
    cout << "Enter number of edges: ";
    cin >> E;
    cout << "Enter edges (u v):\n";
    for(int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }
    g.display();
    int start;
    cout << "Enter starting vertex: ";
    cin >> start;
    g.BFS(start);
    g.DFS(start);
    return 0;
}
