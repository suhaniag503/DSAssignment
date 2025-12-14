#include <iostream>
using namespace std;

const int MAXV = 20;
const int MAXE = MAXV * MAXV;

struct Edge {
    int u, v, w;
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

void acceptMatrix(int matrix[MAXV][MAXV], int &n) {
    cout << "Enter number of vertices: "; cin >> n;
    cout << "Enter adjacency matrix (enter 0 if no edge):\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> matrix[i][j];
}

int buildEdgeList(int matrix[MAXV][MAXV], int n, Edge edges[]) {
    int e = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) // Only upper triangle for undirected
            if (matrix[i][j] > 0) {
                edges[e].u = i;
                edges[e].v = j;
                edges[e].w = matrix[i][j];
                e++;
            }
    return e;
}

void kruskalMST(int matrix[MAXV][MAXV], int n) {
    Edge edges[MAXE];
    int totalEdges = buildEdgeList(matrix, n, edges);

    // Sort edges by weight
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
    int matrix[MAXV][MAXV], n;
    acceptMatrix(matrix, n);
    kruskalMST(matrix, n);
    return 0;
}
