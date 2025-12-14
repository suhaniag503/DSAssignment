#include <iostream>
#include <climits>
using namespace std;

const int MAX = 20;

struct Node {
    int dest;
    int weight;
    Node* next;
};

void addEdge(Node* adj[], int u, int v, int w) {
    Node* n = new Node; n->dest = v; n->weight = w; n->next = adj[u]; adj[u] = n;
    Node* m = new Node; m->dest = u; m->weight = w; m->next = adj[v]; adj[v] = m;
}

void acceptGraph(Node* adj[], int &n) {
    int edges, u, v, w;
    cout << "Enter number of vertices: "; cin >> n;
    for (int i = 0; i < n; ++i) adj[i] = NULL;
    cout << "Enter number of edges: "; cin >> edges;
    for (int k = 0; k < edges; ++k) {
        cout << "Enter edge " << k+1 << " (u v weight): ";
        cin >> u >> v >> w;
        addEdge(adj, u, v, w);
    }
}

void dijkstra(Node* adj[], int n, int src, int dest) {
    int dist[MAX], visited[MAX] = {0}, prev[MAX];
    for (int i = 0; i < n; i++) { dist[i] = INT_MAX; prev[i] = -1; }
    dist[src] = 0;

    for (int count = 0; count < n; count++) {
        int u = -1, minDist = INT_MAX;
        for (int i = 0; i < n; i++)
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        if (u == -1) break;
        visited[u] = 1;
        Node* temp = adj[u];
        while (temp) {
            int v = temp->dest;
            if (dist[u] + temp->weight < dist[v]) {
                dist[v] = dist[u] + temp->weight;
                prev[v] = u;
            }
            temp = temp->next;
        }
    }
    // Output path and distance
    if (dist[dest] == INT_MAX) {
        cout << "No path from " << src << " to " << dest << "." << endl;
        return;
    }
    cout << "Shortest Distance from " << src << " to " << dest << ": " << dist[dest] << endl;
    cout << "Path: ";
    int path[MAX], idx = 0, cur = dest;
    while (cur != -1) { path[idx++] = cur; cur = prev[cur]; }
    for (int i = idx - 1; i >= 0; i--) cout << path[i] << " ";
    cout << endl;
}

int main() {
    Node* adj[MAX];
    int n = 0, src, dest;
    acceptGraph(adj, n);
    cout << "Enter Source Vertex (0.." << n-1 << "): "; cin >> src;
    cout << "Enter Destination Vertex (0.." << n-1 << "): "; cin >> dest;
    dijkstra(adj, n, src, dest);
    return 0;
}
