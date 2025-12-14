#include <iostream>
#include <cstring>
using namespace std;

struct Product {
    char code[20];
    char name[50];
    float price;
    int quantity;
    char dateReceived[15];
    char expDate[15]; // Format: YYYY-MM-DD
    Product* left;
    Product* right;
};

// Insert product into BST (organized by Product Code)
Product* insert(Product* root, const char code[], const char name[], float price, int qty, const char dateRec[], const char expDate[]) {
    if (root == NULL) {
        Product* prod = new Product;
        strcpy(prod->code, code);
        strcpy(prod->name, name);
        prod->price = price;
        prod->quantity = qty;
        strcpy(prod->dateReceived, dateRec);
        strcpy(prod->expDate, expDate);
        prod->left = prod->right = NULL;
        return prod;
    }
    if (strcmp(code, root->code) < 0)
        root->left = insert(root->left, code, name, price, qty, dateRec, expDate);
    else if (strcmp(code, root->code) > 0)
        root->right = insert(root->right, code, name, price, qty, dateRec, expDate);
    else
        cout << "Duplicate product code NOT allowed.\n";
    return root;
}

// Display all products in inventory (Inorder Traversal)
void displayInorder(Product* root) {
    if (root == NULL) return;
    displayInorder(root->left);
    cout << "Code: " << root->code << ", Name: " << root->name
         << ", Price: " << root->price << ", Qty: " << root->quantity
         << ", Received: " << root->dateReceived << ", Expiry: " << root->expDate << endl;
    displayInorder(root->right);
}

// Check if product expired versus current date (format "YYYY-MM-DD")
bool isExpired(const char expDate[], const char currDate[]) {
    return strcmp(expDate, currDate) < 0;
}

// Delete product by code
Product* deleteByCode(Product* root, const char code[]) {
    if (root == NULL) {
        cout << "Product not found.\n";
        return NULL;
    }
    if (strcmp(code, root->code) < 0)
        root->left = deleteByCode(root->left, code);
    else if (strcmp(code, root->code) > 0)
        root->right = deleteByCode(root->right, code);
    else {
        // Node with one child or none
        if (!root->left) {
            Product* temp = root->right;
            delete root;
            cout << "Product deleted.\n";
            return temp;
        } else if (!root->right) {
            Product* temp = root->left;
            delete root;
            cout << "Product deleted.\n";
            return temp;
        }
        // Node with two children
        Product* succParent = root;
        Product* succ = root->right;
        while (succ->left) {
            succParent = succ;
            succ = succ->left;
        }
        // Copy successor data to root
        strcpy(root->code, succ->code);
        strcpy(root->name, succ->name);
        root->price = succ->price;
        root->quantity = succ->quantity;
        strcpy(root->dateReceived, succ->dateReceived);
        strcpy(root->expDate, succ->expDate);
        // Delete successor
        if (succParent != root)
            succParent->left = deleteByCode(succParent->left, succ->code);
        else
            succParent->right = deleteByCode(succParent->right, succ->code);
    }
    return root;
}

// Recursively delete all expired products
Product* deleteAllExpired(Product* root, const char currDate[]) {
    if (root == NULL) return NULL;
    root->left = deleteAllExpired(root->left, currDate);
    root->right = deleteAllExpired(root->right, currDate);
    if (isExpired(root->expDate, currDate)) {
        Product* temp = deleteByCode(root, root->code);
        return temp; // Return root in case it changes
    }
    return root;
}

int main() {
    Product* root = NULL;
    int choice;
    char currDate[15];
    cout << "Enter current date (YYYY-MM-DD): ";
    cin >> currDate;

    do {
        cout << "\n==== Product Inventory Menu ====\n";
        cout << "1. Insert Product\n";
        cout << "2. Display Inventory\n";
        cout << "3. Delete Product by Code\n";
        cout << "4. Delete ALL Expired Products\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                char code[20], name[50], dateRec[15], expDate[15];
                float price;
                int qty;
                cin.ignore();
                cout << "Enter Product Code: ";
                cin.getline(code, 20);
                cout << "Enter Product Name: ";
                cin.getline(name, 50);
                cout << "Enter Price: ";
                cin >> price;
                cout << "Enter Quantity in Stock: ";
                cin >> qty;
                cin.ignore();
                cout << "Enter Date Received (YYYY-MM-DD): ";
                cin.getline(dateRec, 15);
                cout << "Enter Expiration Date (YYYY-MM-DD): ";
                cin.getline(expDate, 15);
                root = insert(root, code, name, price, qty, dateRec, expDate);
                break;
            }
            case 2:
                cout << "Inventory:" << endl;
                displayInorder(root);
                break;
            case 3: {
                char code[20];
                cin.ignore();
                cout << "Enter Product Code to delete: ";
                cin.getline(code, 20);
                root = deleteByCode(root, code);
                break;
            }
            case 4:
                root = deleteAllExpired(root, currDate);
                cout << "All expired products have been deleted (if any).\n";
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
