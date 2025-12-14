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
        cout << "Duplicate values not allowed.\n";
    return root;
}

// Search for a value in BST
bool searchBST(BSTNode* root, int value) {
    if (root == NULL)
        return false;
    if (root->data == value)
        return true;
    else if (value < root->data)
        return searchBST(root->left, value);
    else
        return searchBST(root->right, value);
}

// Find the minimum value node
int findMin(BSTNode* root) {
    if (root == NULL) {
        cout << "BST is empty.\n";
        return -1; // error value
    }
    while (root->left != NULL)
        root = root->left;
    return root->data;
}

// Find the maximum value node
int findMax(BSTNode* root) {
    if (root == NULL) {
        cout << "BST is empty.\n";
        return -1; // error value
    }
    while (root->right != NULL)
        root = root->right;
    return root->data;
}

// Inorder Display
void inorderDisplay(BSTNode* root) {
    if (root == NULL)
        return;
    inorderDisplay(root->left);
    cout << root->data << " ";
    inorderDisplay(root->right);
}

int main() {
    BSTNode* root = NULL;
    int choice, value;
    do {
        cout << "\n====== BST Menu ======\n";
        cout << "1. Insert Node\n";
        cout << "2. Inorder Display of BST\n";
        cout << "3. Search for a Value\n";
        cout << "4. Find Minimum Value\n";
        cout << "5. Find Maximum Value\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insertBST(root, value);
                break;
            case 2:
                cout << "BST (Inorder traversal): ";
                inorderDisplay(root);
                cout << endl;
                break;
            case 3:
                cout << "Enter value to search: ";
                cin >> value;
                if (searchBST(root, value))
                    cout << "Value found in BST.\n";
                else
                    cout << "Value not found.\n";
                break;
            case 4:
                value = findMin(root);
                if (value != -1)
                    cout << "Minimum value in BST: " << value << endl;
                break;
            case 5:
                value = findMax(root);
                if (value != -1)
                    cout << "Maximum value in BST: " << value << endl;
                break;
            case 6:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again!\n";
        }
    } while (choice != 6);
    return 0;
}
