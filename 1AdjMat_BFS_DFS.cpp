#include <iostream>
#include <queue>
using namespace std;

#define MAX 20

class Graph {
    int adj[MAX][MAX];
    int vertices;

public:
    Graph(int v) {
        vertices = v;
        for (int i = 0; i < vertices; i++)
            for (int j = 0; j < vertices; j++)
                adj[i][j] = 0;
    }

    void addEdge(int src, int dest) {
        if (src >= 0 && dest >= 0 && src < vertices && dest < vertices) {
            adj[src][dest] = 1;
            adj[dest][src] = 1; 
        } else {
            cout << "Invalid edge!" << endl;
        }
    }

    void displayMatrix() {
        cout << "\nAdjacency Matrix:\n";
        for (int i = 0; i < vertices; i++) {
            for (int j = 0; j < vertices; j++)
                cout << adj[i][j] << " ";
            cout << endl;
        }
    }

    void BFS(int start) {
        bool visited[MAX] = {false};
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nBFS Traversal: ";

        while (!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";

            for (int i = 0; i < vertices; i++) {
                if (adj[v][i] == 1 && !visited[i]) {
                    q.push(i);
                    visited[i] = true;
                }
            }
        }
        cout << endl;
    }

    void DFSUtil(int v, bool visited[]) {
        visited[v] = true;
        cout << v << " ";

        for (int i = 0; i < vertices; i++) {
            if (adj[v][i] == 1 && !visited[i])
                DFSUtil(i, visited);
        }
    }

    void DFS(int start) {
        bool visited[MAX] = {false};
        cout << "\nDFS Traversal: ";
        DFSUtil(start, visited);
        cout << endl;
    }
};

int main() {
    int vertices, edges;
    cout << "Enter number of vertices: ";
    cin >> vertices;

    Graph g(vertices);

    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter edges (u v):" << endl;
    for (int i = 0; i < edges; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    g.displayMatrix();

    int start;
    cout << "\nEnter starting vertex for traversal: ";
    cin >> start;

    g.BFS(start);
    g.DFS(start);

    return 0;
}
