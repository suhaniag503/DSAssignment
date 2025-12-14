#include <iostream>
using namespace std;

const int MAX = 20;

void acceptGraph(int adj[MAX][MAX], int &n) {
    int edges, u, v, directed;
    cout << "Enter number of vertices: ";
    cin >> n;
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            adj[i][j] = 0;

    cout << "Is the graph directed? (1=Yes, 0=No): ";
    cin >> directed;
    cout << "Enter number of edges: ";
    cin >> edges;
    for (int k = 0; k < edges; ++k) {
        cout << "Enter Edge " << k+1 << " (From Vertex 0.." << n-1 << " to Vertex 0.." << n-1 << "):\n";
        cin >> u >> v;
        adj[u][v] = 1;
        if (!directed)
            adj[v][u] = 1;
    }
}

void displayMatrix(int adj[MAX][MAX], int n) {
    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            cout << adj[i][j] << " ";
        cout << endl;
    }
}

// BFS traversal
void bfs(int adj[MAX][MAX], int n, int start) {
    int visited[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;
    queue[rear++] = start;
    visited[start] = 1;
    cout << "\nBFS Traversal: ";
    while (front < rear) {
        int curr = queue[front++];
        cout << curr << " ";
        for (int i = 0; i < n; ++i) {
            if (adj[curr][i] && !visited[i]) {
                queue[rear++] = i;
                visited[i] = 1;
            }
        }
    }
    cout << endl;
}

// DFS traversal
void dfsUtil(int adj[MAX][MAX], int n, int curr, int visited[MAX]) {
    cout << curr << " ";
    visited[curr] = 1;
    for (int i = 0; i < n; ++i) {
        if (adj[curr][i] && !visited[i])
            dfsUtil(adj, n, i, visited);
    }
}

void dfs(int adj[MAX][MAX], int n, int start) {
    int visited[MAX] = {0};
    cout << "\nDFS Traversal: ";
    dfsUtil(adj, n, start, visited);
    cout << endl;
}

int main() {
    int adj[MAX][MAX], n = 0, choice;
    do {
        cout << "\n==== GRAPH MENU ====\n";
        cout << "1. Accept Graph (Adjacency Matrix)\n";
        cout << "2. Display Adjacency Matrix\n";
        cout << "3. BFS Traversal\n";
        cout << "4. DFS Traversal\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                acceptGraph(adj, n);
                break;
            case 2:
                displayMatrix(adj, n);
                break;
            case 3: {
                int s;
                cout << "Enter start vertex (0.." << n-1 << "): ";
                cin >> s;
                bfs(adj, n, s);
                break;
            }
            case 4: {
                int s;
                cout << "Enter start vertex (0.." << n-1 << "): ";
                cin >> s;
                dfs(adj, n, s);
                break;
            }
            case 5:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);
    return 0;
}
