#include <iostream>
using namespace std;

struct BSTNode {
    int key;
    BSTNode* left;
    BSTNode* right;
};

// Insert a key in BST
BSTNode* insert(BSTNode* root, int key) {
    if (root == NULL) {
        BSTNode* n = new BSTNode;
        n->key = key;
        n->left = n->right = NULL;
        return n;
    }
    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    else
        cout << "Duplicate key NOT inserted.\n";
    return root;
}

// Find a key in BST
bool find(BSTNode* root, int key) {
    while (root != NULL) {
        if (key == root->key)
            return true;
        else if (key < root->key)
            root = root->left;
        else
            root = root->right;
    }
    return false;
}

// Find minimum node pointer (used for deletion)
BSTNode* findMin(BSTNode* root) {
    if (!root) return NULL;
    while (root->left)
        root = root->left;
    return root;
}

// Delete a key from BST
BSTNode* deleteNode(BSTNode* root, int key) {
    if (root == NULL) {
        cout << "Key not found.\n";
        return NULL;
    }
    if (key < root->key)
        root->left = deleteNode(root->left, key);
    else if (key > root->key)
        root->right = deleteNode(root->right, key);
    else {
        // One child or no child
        if (!root->left) {
            BSTNode* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            BSTNode* temp = root->left;
            delete root;
            return temp;
        }
        // Node with two children, get inorder successor
        BSTNode* temp = findMin(root->right);
        root->key = temp->key;
        root->right = deleteNode(root->right, temp->key);
    }
    return root;
}

// Show BST keys Inorder
void inorder(BSTNode* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    BSTNode* root = NULL;
    int choice, key;
    do {
        cout << "\n===== BST Numeric Keys Menu =====\n";
        cout << "1. Insert\n";
        cout << "2. Delete\n";
        cout << "3. Find\n";
        cout << "4. Show (inorder traversal)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> key;
                root = insert(root, key);
                break;
            case 2:
                cout << "Enter key to delete: ";
                cin >> key;
                root = deleteNode(root, key);
                break;
            case 3:
                cout << "Enter key to find: ";
                cin >> key;
                if (find(root, key))
                    cout << "Key FOUND in BST.\n";
                else
                    cout << "Key NOT found.\n";
                break;
            case 4:
                cout << "BST keys (inorder): ";
                inorder(root);
                cout << endl;
                break;
            case 5:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
