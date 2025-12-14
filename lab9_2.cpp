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

void primMST(Node* adj[], int n) {
    int selected[MAX] = {0}, edges = 0, totalCost = 0;
    selected[0] = 1; // Start from vertex 0

    cout << "\nPrim's MST Edges:\n";
    while (edges < n - 1) {
        int minW = INT_MAX, u = -1, v = -1;
        for (int i = 0; i < n; i++) {
            if (selected[i]) {
                Node* temp = adj[i];
                while (temp) {
                    if (!selected[temp->dest] && temp->weight < minW) {
                        minW = temp->weight; u = i; v = temp->dest;
                    }
                    temp = temp->next;
                }
            }
        }
        if (u != -1 && v != -1) {
            cout << u << " - " << v << " : " << minW << endl;
            selected[v] = 1;
            totalCost += minW;
            edges++;
        }
    }
    cout << "Total Cost: " << totalCost << endl;
}

int main() {
    Node* adj[MAX];
    int n = 0;

    acceptGraph(adj, n);
    primMST(adj, n);

    return 0;
}
