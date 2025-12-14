#include <iostream>
using namespace std;

const int MAXV = 20;
const int MAXE = 50;

struct Edge {
    int u, v, w;
};

struct Node {
    int dest;
    int weight;
    Node* next;
};

// Disjoint Set (Union-Find)
int parent[MAXV];
int find_set(int x) {
    while (parent[x] != x)
        x = parent[x];
    return x;
}
void union_set(int x, int y) {
    int xset = find_set(x), yset = find_set(y);
    parent[xset] = yset;
}

// Adjacency list helpers
void addEdge(Node* adj[], int u, int v, int w) {
    Node* n = new Node;
    n->dest = v;
    n->weight = w;
    n->next = adj[u];
    adj[u] = n;

    Node* m = new Node;
    m->dest = u;
    m->weight = w;
    m->next = adj[v];
    adj[v] = m;
}

// Build edge list for Kruskal's algorithm
int buildEdgeList(Node* adj[], int n, Edge edges[]) {
    int e = 0;
    for (int i = 0; i < n; ++i) {
        Node* temp = adj[i];
        while (temp) {
            if (i < temp->dest) { // avoid duplicate edges
                edges[e].u = i;
                edges[e].v = temp->dest;
                edges[e].w = temp->weight;
                e++;
            }
            temp = temp->next;
        }
    }
    return e;
}

void acceptGraph(Node* adj[], int& n) {
    int edges, u, v, w;
    cout << "Enter number of vertices: "; cin >> n;
    for (int i = 0; i < n; ++i) adj[i] = NULL;
    cout << "Enter number of edges: "; cin >> edges;
    for (int k = 0; k < edges; ++k) {
        cout << "Enter edge " << k + 1 << " (u v weight): ";
        cin >> u >> v >> w;
        addEdge(adj, u, v, w);
    }
}

void kruskalMST(Node* adj[], int n) {
    Edge edges[MAXE];
    int totalEdges = buildEdgeList(adj, n, edges);

    // Sort edges by weight (simple bubble sort)
    for (int i = 0; i < totalEdges - 1; ++i)
        for (int j = i + 1; j < totalEdges; ++j)
            if (edges[j].w < edges[i].w) {
                Edge temp = edges[i];
                edges[i] = edges[j];
                edges[j] = temp;
            }

    // Init disjoint sets
    for (int i = 0; i < n; ++i)
        parent[i] = i;

    int mstEdges = 0, totalCost = 0;
    cout << "\nKruskal's MST Edges:\n";
    for (int i = 0; i < totalEdges && mstEdges < n - 1; ++i) {
        int u = edges[i].u, v = edges[i].v;
        int setU = find_set(u), setV = find_set(v);
        if (setU != setV) {
            cout << u << " - " << v << " : " << edges[i].w << endl;
            totalCost += edges[i].w;
            union_set(setU, setV);
            mstEdges++;
        }
    }
    cout << "Total Cost of MST: " << totalCost << endl;
}

int main() {
    Node* adj[MAXV];
    int n = 0;
    acceptGraph(adj, n);
    kruskalMST(adj, n);
    return 0;
}

