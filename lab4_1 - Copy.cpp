#include <iostream>
using namespace std;

struct GLLNode {
    char data[10];
    GLLNode* next;
    GLLNode* sublist;

    GLLNode(const char* val) {
        int i = 0;
        while(val[i] != '\0') {
            data[i] = val[i];
            i++;
        }
        data[i] = '\0';
        next = NULL;
        sublist = NULL;
    }
};

// Display function (recursive)
void displayGLL(GLLNode* head) {
    cout << "{";
    while (head != NULL) {
        if (head->sublist != NULL) {
            displayGLL(head->sublist);   // Nested set
        } else {
            cout << head->data;          // Element
        }
        head = head->next;
        if (head != NULL) cout << ", ";
    }
    cout << "}";
}

// Take set elements from user (recursive for nested sets)
GLLNode* createSetFromUser() {
    int n;
    cout << "Number of elements in this set: ";
    cin >> n;

    GLLNode *head = NULL, *tail = NULL;
    for (int i = 0; i < n; ++i) {
        int type;
        cout << "\nElement " << i+1 << ": Choose type:\n";
        cout << "1. Normal (single value)\n";
        cout << "2. Nested set\n";
        cout << "Choice: ";
        cin >> type;

        if (type == 1) {
            char val[10];
            cout << "Enter value: ";
            cin >> val;
            GLLNode* node = new GLLNode(val);
            if (head == NULL) head = node;
            else tail->next = node;
            tail = node;
        }
        else if (type == 2) {
            cout << "--- Enter nested set ---\n";
            GLLNode* node = new GLLNode(""); // Empty data for nested set
            node->sublist = createSetFromUser(); // Recursive input
            if (head == NULL) head = node;
            else tail->next = node;
            tail = node;
        }
        else {
            cout << "Invalid choice, skipping.\n";
        }
    }
    return head;
}

int main() {
    cout << "Enter Main Set S:\n";
    GLLNode* S = createSetFromUser();

    cout << "\nSet S in correct notation:\n";
    displayGLL(S);
    cout << endl;

    // Memory cleanup can be added if required.
    return 0;
}
