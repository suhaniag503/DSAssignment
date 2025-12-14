#include <iostream>
using namespace std;

struct BSTNode {
    int data;
    BSTNode* left;
    BSTNode* right;
};

// Insert node into BST (Create & Insert)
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

// Count total number of nodes
int countNodes(BSTNode* root) {
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Compute height of BST
int heightBST(BSTNode* root) {
    if (root == NULL)
        return 0;
    int leftHt = heightBST(root->left);
    int rightHt = heightBST(root->right);
    return 1 + (leftHt > rightHt ? leftHt : rightHt);
}

// Mirror Image (swap left and right recursively)
void mirrorBST(BSTNode* root) {
    if (root == NULL)
        return;
    BSTNode* temp = root->left;
    root->left = root->right;
    root->right = temp;
    mirrorBST(root->left);
    mirrorBST(root->right);
}

// Inorder display (to visualize original or mirrored tree)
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
        cout << "\n========= BST Advance Menu =========\n";
        cout << "1. Insert Node\n";
        cout << "2. Inorder Display\n";
        cout << "3. Count Total Number of Nodes\n";
        cout << "4. Compute Height of BST\n";
        cout << "5. Mirror Image BST\n";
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
                cout << "BST (Inorder): ";
                inorderDisplay(root);
                cout << endl;
                break;
            case 3:
                cout << "Total number of nodes: " << countNodes(root) << endl;
                break;
            case 4:
                cout << "Height of BST: " << heightBST(root) << endl;
                break;
            case 5:
                mirrorBST(root);
                cout << "BST has been mirrored (inorder now shows mirrored tree).\n";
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
