#include <iostream>
using namespace std;

struct BSTNode {
    int data;
    BSTNode* left;
    BSTNode* right;
};

// Insert node into BST
BSTNode* insertBST(BSTNode* root, int value) {
    if (root == NULL) {
        BSTNode* newNode = new BSTNode;
        newNode->data = value;
        newNode->left = newNode->right = NULL;
        return newNode;
    }
    if (value < root->data)
        root->left = insertBST(root->left, value);
    else if (value > root->data)
        root->right = insertBST(root->right, value);
    else
        cout << "Duplicate values not allowed in BST.\n";
    return root;
}

// Find the smallest node in a subtree (used for deletion)
BSTNode* findMin(BSTNode* node) {
    while (node && node->left != NULL)
        node = node->left;
    return node;
}

// Delete node from BST
BSTNode* deleteBST(BSTNode* root, int value) {
    if (root == NULL) {
        cout << "Value not found in BST.\n";
        return NULL;
    }
    if (value < root->data)
        root->left = deleteBST(root->left, value);
    else if (value > root->data)
        root->right = deleteBST(root->right, value);
    else {
        // Node with only one child or no child
        if (root->left == NULL) {
            BSTNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            BSTNode* temp = root->left;
            delete root;
            return temp;
        }
        // Node with two children: Get inorder successor (smallest in right subtree)
        BSTNode* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteBST(root->right, temp->data);
    }
    return root;
}

// Levelwise display (Breadth-First using manual queue)
void levelwiseDisplay(BSTNode* root) {
    if (root == NULL) {
        cout << "Tree is empty.\n";
        return;
    }
    // Manual queue implementation
    BSTNode* queue[100];
    int front = 0, rear = 0;

    queue[rear++] = root;
    while (front < rear) {
        int nodesInLevel = rear - front;
        for (int i = 0; i < nodesInLevel; i++) {
            BSTNode* current = queue[front++];
            cout << current->data << " ";
            if (current->left)
                queue[rear++] = current->left;
            if (current->right)
                queue[rear++] = current->right;
        }
        cout << endl;
    }
}

int main() {
    BSTNode* root = NULL;
    int choice, value;
    do {
        cout << "\n========== BST Menu ==========\n";
        cout << "1. Insert (Create/Insert Node)\n";
        cout << "2. Delete Node\n";
        cout << "3. Levelwise Display\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insertBST(root, value);
                break;
            case 2:
                cout << "Enter value to delete: ";
                cin >> value;
                root = deleteBST(root, value);
                break;
            case 3:
                cout << "\nLevelwise Display (each line = one level):\n";
                levelwiseDisplay(root);
                break;
            case 4:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again!\n";
        }
    } while (choice != 4);
    return 0;
}
