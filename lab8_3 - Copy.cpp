#include <iostream>
#include <cstring>
using namespace std;

struct Employee {
    int empid;
    char name[50];
    char dept[30];
    Employee* left;
    Employee* right;
};

// Insert employee record into BST based on empid
Employee* insert(Employee* root, int empid, const char name[], const char dept[]) {
    if (root == NULL) {
        Employee* emp = new Employee;
        emp->empid = empid;
        strcpy(emp->name, name);
        strcpy(emp->dept, dept);
        emp->left = emp->right = NULL;
        return emp;
    }
    if (empid < root->empid)
        root->left = insert(root->left, empid, name, dept);
    else if (empid > root->empid)
        root->right = insert(root->right, empid, name, dept);
    else
        cout << "Employee ID already exists!\n";
    return root;
}

// Search for an employee record
Employee* search(Employee* root, int empid) {
    while (root != NULL) {
        if (empid == root->empid)
            return root;
        else if (empid < root->empid)
            root = root->left;
        else
            root = root->right;
    }
    return NULL;
}

// Display all employee records in ascending order of empid
void inorder(Employee* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << "EmpID: " << root->empid << ", Name: " << root->name
         << ", Dept: " << root->dept << endl;
    inorder(root->right);
}

int main() {
    Employee* root = NULL;
    int choice;

    do {
        cout << "\n===== Employee Tree Menu =====\n";
        cout << "1. Insert Employee Record\n";
        cout << "2. Search Employee by EmpID\n";
        cout << "3. Display All Employees (Sorted by EmpID)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                int empid;
                char name[50], dept[30];
                cout << "Enter EmpID: ";
                cin >> empid;
                cin.ignore(); // flush buffer before getline
                cout << "Enter Name: ";
                cin.getline(name, 50);
                cout << "Enter Department: ";
                cin.getline(dept, 30);
                root = insert(root, empid, name, dept);
                break;
            }
            case 2: {
                int empid;
                cout << "Enter EmpID to search: ";
                cin >> empid;
                Employee* res = search(root, empid);
                if (res) {
                    cout << "Record Found!\n";
                    cout << "EmpID: " << res->empid << ", Name: " << res->name
                         << ", Dept: " << res->dept << endl;
                } else {
                    cout << "Employee not found!\n";
                }
                break;
            }
            case 3:
                cout << "Employees (sorted by EmpID):\n";
                inorder(root);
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
