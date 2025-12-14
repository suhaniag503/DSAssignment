#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
};

Node* createNode(int val) {
    Node* temp = new Node;
    temp->data = val;
    temp->left = temp->right = NULL;
    return temp;
}

// Simple insert as BST to construct tree
Node* insert(Node* root, int val) {
    if (root == NULL)
        return createNode(val);
    if (val < root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);
    return root;
}

// Non-recursive Inorder Traversal
void inorderNonrec(Node* root) {
    Node* stack[100]; int top = -1;
    Node* curr = root;
    while (curr != NULL || top >= 0) {
        while (curr != NULL) {
            stack[++top] = curr;
            curr = curr->left;
        }
        curr = stack[top--];
        cout << curr->data << " ";
        curr = curr->right;
    }
    cout << endl;
}

// Non-recursive Preorder Traversal
void preorderNonrec(Node* root) {
    if (root == NULL) return;
    Node* stack[100]; int top = -1;
    stack[++top] = root;
    while (top >= 0) {
        Node* curr = stack[top--];
        cout << curr->data << " ";
        if (curr->right) stack[++top] = curr->right; // right first for correct order
        if (curr->left) stack[++top] = curr->left;
    }
    cout << endl;
}

// Display number of leaf nodes (non-recursive)
void countLeaves(Node* root) {
    if (root == NULL) {
        cout << "Number of leaf nodes: 0\n";
        return;
    }
    int count = 0;
    Node* stack[100]; int top = -1;
    stack[++top] = root;
    while (top >= 0) {
        Node* curr = stack[top--];
        if (curr->left == NULL && curr->right == NULL)
            count++;
        if (curr->right) stack[++top] = curr->right;
        if (curr->left) stack[++top] = curr->left;
    }
    cout << "Number of leaf nodes: " << count << endl;
}

// Non-recursive Mirror Image (swap left and right iteratively)
void mirrorNonrec(Node* root) {
    if (root == NULL) return;
    Node* stack[100]; int top = -1;
    stack[++top] = root;
    while (top >= 0) {
        Node* curr = stack[top--];
        // Swap
        Node* temp = curr->left;
        curr->left = curr->right;
        curr->right = temp;
        if (curr->left) stack[++top] = curr->left;
        if (curr->right) stack[++top] = curr->right;
    }
    cout << "Tree mirrored successfully.\n";
}

int main() {
    Node* root = NULL;
    int choice, val;
    do {
        cout << "\n========= Binary Tree Menu =========\n";
        cout << "1. Insert Node\n";
        cout << "2. Inorder Traversal (Nonrecursive)\n";
        cout << "3. Preorder Traversal (Nonrecursive)\n";
        cout << "4. Number of Leaf Nodes\n";
        cout << "5. Mirror Image\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> val;
                root = insert(root, val);
                break;
            case 2:
                cout << "Inorder Traversal: ";
                inorderNonrec(root);
                break;
            case 3:
                cout << "Preorder Traversal: ";
                preorderNonrec(root);
                break;
            case 4:
                countLeaves(root);
                break;
            case 5:
                mirrorNonrec(root);
                cout << "You may use traversal to see changed structure.\n";
                break;
            case 6:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 6);
    return 0;
}
