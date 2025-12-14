#include <iostream>
#include <string>
using namespace std;

struct Node {
    string name;
    Node* next;
};

void insert(Node*& head, string name) {
    Node* n = new Node{name, nullptr};
    n->next = head;
    head = n;
}

bool exists(Node* head, string name) {
    for (; head; head = head->next)
        if (head->name == name)
            return true;
    return false;
}

void displaySet(Node* head) {
    if (!head) {
        cout << "Set is empty.\n";
        return;
    }
    while (head) {
        cout << head->name << " ";
        head = head->next;
    }
    cout << '\n';
}

void intersection(Node* a, Node* b) {
    cout << "Students who like both Cricket and Football:\n";
    bool found = false;
    for (Node* ai = a; ai; ai = ai->next) {
        if (exists(b, ai->name)) {
            cout << ai->name << " ";
            found = true;
        }
    }
    if (!found) cout << "None";
    cout << '\n';
}

void symmetricDifference(Node* a, Node* b) {
    cout << "Students who like either Cricket or Football but not both:\n";
    bool found = false;
    for (Node* ai = a; ai; ai = ai->next)
        if (!exists(b, ai->name)) {
            cout << ai->name << " ";
            found = true;
        }
    for (Node* bi = b; bi; bi = bi->next)
        if (!exists(a, bi->name)) {
            cout << bi->name << " ";
            found = true;
        }
    if (!found) cout << "None";
    cout << '\n';
}

void countNeither(Node* all, Node* a, Node* b) {
    int count = 0;
    for (Node* curr = all; curr; curr = curr->next) 
        if (!exists(a, curr->name) && !exists(b, curr->name))
            count++;
    cout << "Number of students who like neither Cricket nor Football: " << count << '\n';
}

void cleanup(Node*& head) {
    while(head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* all = nullptr; // Universal set
    Node* A = nullptr;   // Cricket
    Node* B = nullptr;   // Football

    int choice;
    string name;

    cout << "----- Set Operations: Cricket & Football -----\n";
    cout << "Build initial universal set (all students).\n";
    int n;
    cout << "Enter number of students in the class: ";
    cin >> n;
    cout << "Enter names of all students:\n";
    for (int i = 0; i < n; ++i) {
        cin >> name;
        insert(all, name);
    }

    do {
        cout << "\nMenu:\n";
        cout << "1. Display all students\n";
        cout << "2. Insert student into Cricket (Set A)\n";
        cout << "3. Insert student into Football (Set B)\n";
        cout << "4. Display students liking Cricket (Set A)\n";
        cout << "5. Display students liking Football (Set B)\n";
        cout << "6. Display students who like both (Intersection)\n";
        cout << "7. Display students liking only one sport (Symmetric Difference)\n";
        cout << "8. Display number who like neither sport\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                cout << "\nAll students:\n";
                displaySet(all);
                break;
            case 2:
                cout << "Enter name to add to Cricket: ";
                cin >> name;
                if (exists(all, name)) {
                    if (!exists(A, name))
                        insert(A, name);
                    else
                        cout << name << " already in Set A.\n";
                } else {
                    cout << name << " is not in the class (universe).\n";
                }
                break;
            case 3:
                cout << "Enter name to add to Football: ";
                cin >> name;
                if (exists(all, name)) {
                    if (!exists(B, name))
                        insert(B, name);
                    else
                        cout << name << " already in Set B.\n";
                } else {
                    cout << name << " is not in the class (universe).\n";
                }
                break;
            case 4:
                cout << "Students who like Cricket:\n";
                displaySet(A);
                break;
            case 5:
                cout << "Students who like Football:\n";
                displaySet(B);
                break;
            case 6:
                intersection(A, B);
                break;
            case 7:
                symmetricDifference(A, B);
                break;
            case 8:
                countNeither(all, A, B);
                break;
            case 0:
                cout << "Exiting.\n";
                break;
            default:
                cout << "Invalid choice, try again.\n";
        }
    } while (choice != 0);

    // Cleanup all memory
    cleanup(all);
    cleanup(A);
    cleanup(B);

    return 0;
}
