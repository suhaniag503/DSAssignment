#include <iostream>
#include <climits>
using namespace std;

const int MAXV = 20;

void acceptMatrix(int matrix[MAXV][MAXV], int &n) {
    cout << "Enter number of vertices: ";
    cin >> n;
    cout << "Enter adjacency matrix (enter 0 if no edge):\n";
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> matrix[i][j];
}

void dijkstra(int matrix[MAXV][MAXV], int n, int src, int dest) {
    int dist[MAXV], prev[MAXV], visited[MAXV] = {0};
    for (int i = 0; i < n; i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
    }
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
        for (int v = 0; v < n; v++) {
            if (matrix[u][v] > 0 && !visited[v]) {
                if (dist[u] + matrix[u][v] < dist[v]) {
                    dist[v] = dist[u] + matrix[u][v];
                    prev[v] = u;
                }
            }
        }
    }
    // Output path and distance
    if (dist[dest] == INT_MAX) {
        cout << "No path from " << src << " to " << dest << ".\n";
        return;
    }
    cout << "Shortest distance from " << src << " to " << dest << ": " << dist[dest] << endl;
    cout << "Path: ";
    int path[MAXV], idx = 0, cur = dest;
    while (cur != -1) {
        path[idx++] = cur;
        cur = prev[cur];
    }
    for (int i = idx - 1; i >= 0; i--) cout << path[i] << " ";
    cout << endl;
}

int main() {
    int matrix[MAXV][MAXV], n, src, dest;
    acceptMatrix(matrix, n);
    cout << "Enter source vertex (0.." << n-1 << "): ";
    cin >> src;
    cout << "Enter destination vertex (0.." << n-1 << "): ";
    cin >> dest;
    dijkstra(matrix, n, src, dest);
    return 0;
}
