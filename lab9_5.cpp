#include <iostream>
using namespace std;

const int MAX = 20;

struct Node {
    int dest;
    Node* next;
};

void addEdge(Node* adj[], int u, int v) {
    Node* n = new Node;
    n->dest = v;
    n->next = adj[u];
    adj[u] = n;
}

void acceptGraph(Node* adj[], int &n) {
    int edges, u, v, directed;
    cout << "Enter number of vertices: "; cin >> n;
    for (int i = 0; i < n; ++i) adj[i] = NULL;
    cout << "Is graph directed? (1=Yes, 0=No): "; cin >> directed;
    cout << "Enter number of edges: "; cin >> edges;
    for (int k = 0; k < edges; ++k) {
        cout << "Enter edge " << k+1 << " (u v): "; cin >> u >> v;
        addEdge(adj, u, v);
        if (!directed) addEdge(adj, v, u);
    }
}

void showAdjList(Node* adj[], int n) {
    cout << "\nAdjacency List:\n";
    for (int i = 0; i < n; ++i) {
        cout << i << ": ";
        Node* temp = adj[i];
        while (temp) {
            cout << temp->dest << " ";
            temp = temp->next;
        }
        cout << endl;
    }
}

// BFS traversal
void bfs(Node* adj[], int n, int start) {
    int visited[MAX] = {0};
    int queue[MAX], front = 0, rear = 0;
    queue[rear++] = start;
    visited[start] = 1;
    cout << "\nBFS: ";
    while (front < rear) {
        int curr = queue[front++];
        cout << curr << " ";
        Node* temp = adj[curr];
        while (temp) {
            if (!visited[temp->dest]) {
                queue[rear++] = temp->dest;
                visited[temp->dest] = 1;
            }
            temp = temp->next;
        }
    }
    cout << endl;
}

// DFS traversal
void dfsUtil(Node* adj[], int curr, int visited[], int n) {
    cout << curr << " ";
    visited[curr] = 1;
    Node* temp = adj[curr];
    while (temp) {
        if (!visited[temp->dest])
            dfsUtil(adj, temp->dest, visited, n);
        temp = temp->next;
    }
}

void dfs(Node* adj[], int n, int start) {
    int visited[MAX] = {0};
    cout << "\nDFS: ";
    dfsUtil(adj, start, visited, n);
    cout << endl;
}

int main() {
    Node* adj[MAX];
    int n = 0, choice;
    do {
        cout << "\n=== Adjacency List Graph Menu ===\n";
        cout << "1. Accept graph\n2. Display adjacency list\n3. BFS traversal\n4. DFS traversal\n5. Exit\n";
        cout << "Enter choice: "; cin >> choice;
        switch(choice) {
            case 1: acceptGraph(adj, n); break;
            case 2: showAdjList(adj, n); break;
            case 3: {int s; cout << "Start vertex: "; cin >> s; bfs(adj, n, s); break;}
            case 4: {int s; cout << "Start vertex: "; cin >> s; dfs(adj, n, s); break;}
            case 5: cout << "Exiting program.\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while(choice != 5);
    return 0;
}
