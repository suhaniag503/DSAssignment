#include <iostream>
#include <cstring>
using namespace std;

struct Product {
    char code[20];
    char name[50];
    float price;
    int quantity;
    char dateReceived[15];
    char expDate[15]; // Format: "YYYY-MM-DD"
    Product* left;
    Product* right;
};

// Insert product into BST (organized by Product Name)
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
    if (strcmp(name, root->name) < 0)
        root->left = insert(root->left, code, name, price, qty, dateRec, expDate);
    else if (strcmp(name, root->name) > 0)
        root->right = insert(root->right, code, name, price, qty, dateRec, expDate);
    else
        cout << "Duplicate product name NOT allowed.\n";
    return root;
}

// Inorder traversal: display all products in inventory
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
    // Simple lexicographical comparison as dates are "YYYY-MM-DD"
    return strcmp(expDate, currDate) < 0;
}

// Preorder traversal: list expired products
void listExpiredPreorder(Product* root, const char currDate[]) {
    if (root == NULL) return;
    if (isExpired(root->expDate, currDate)) {
        cout << "Code: " << root->code << ", Name: " << root->name
             << ", Price: " << root->price << ", Qty: " << root->quantity
             << ", Received: " << root->dateReceived << ", Expiry: " << root->expDate << endl;
    }
    listExpiredPreorder(root->left, currDate);
    listExpiredPreorder(root->right, currDate);
}

int main() {
    Product* root = NULL;
    int choice;
    char currDate[15];

    cout << "Enter current date (YYYY-MM-DD): ";
    cin >> currDate;

    do {
        cout << "\n===== Product Inventory Menu =====\n";
        cout << "1. Insert Product\n";
        cout << "2. Display All Inventory (inorder)\n";
        cout << "3. List Expired Items (preorder)\n";
        cout << "4. Exit\n";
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
                cout << "All Inventory (sorted by Product Name):\n";
                displayInorder(root);
                break;
            case 3:
                cout << "Expired Items (preorder, as per names):\n";
                listExpiredPreorder(root, currDate);
                break;
            case 4:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while(choice != 4);

    return 0;
}
