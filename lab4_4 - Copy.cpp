#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
    Node(int d): data(d), prev(nullptr), next(nullptr) {}
};

void display(Node* head) {
    Node* temp = head;
    cout << "List: ";
    while (temp) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

void insertAtBeg(Node*& head, int val) {
    Node* n = new Node(val);
    n->next = head;
    if (head) head->prev = n;
    head = n;
}

void insertAtEnd(Node*& head, int val) {
    Node* n = new Node(val);
    if (!head) {
        head = n;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = n;
    n->prev = temp;
}

void insertAtPos(Node*& head, int val, int pos) {
    if (pos <= 1) { // insert at start
        insertAtBeg(head, val);
        return;
    }
    Node* temp = head;
    for (int i = 1; temp && i < pos-1; ++i) temp = temp->next;
    if (!temp || !temp->next) { // insert at end
        insertAtEnd(head, val);
        return;
    }
    Node* n = new Node(val);
    n->next = temp->next;
    n->prev = temp;
    temp->next->prev = n;
    temp->next = n;
}

void deleteAtBeg(Node*& head) {
    if (!head) {
        cout << "List is empty.\n";
        return;
    }
    Node* temp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    delete temp;
}

void deleteAtEnd(Node*& head) {
    if (!head) {
        cout << "List is empty.\n";
        return;
    }
    if (!head->next) {
        delete head;
        head = nullptr;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->prev->next = nullptr;
    delete temp;
}

void deleteAtPos(Node*& head, int pos) {
    if (pos <= 1) {
        deleteAtBeg(head);
        return;
    }
    Node* temp = head;
    for (int i = 1; temp && i < pos; ++i) temp = temp->next;
    if (!temp) {
        cout << "Invalid position.\n";
        return;
    }
    if (!temp->next) { // last node
        deleteAtEnd(head);
        return;
    }
    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    delete temp;
}

void cleanup(Node*& head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Node* head = nullptr;
    int choice, val, pos;
    do {
        cout << "\nMenu:\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert at position\n";
        cout << "4. Delete at beginning\n";
        cout << "5. Delete at end\n";
        cout << "6. Delete at position\n";
        cout << "7. Display list\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        switch(choice) {
            case 1:
                cout << "Enter value: "; cin >> val;
                insertAtBeg(head, val);
                break;
            case 2:
                cout << "Enter value: "; cin >> val;
                insertAtEnd(head, val);
                break;
            case 3:
                cout << "Enter value and position: ";
                cin >> val >> pos;
                insertAtPos(head, val, pos);
                break;
            case 4:
                deleteAtBeg(head);
                break;
            case 5:
                deleteAtEnd(head);
                break;
            case 6:
                cout << "Enter position: "; cin >> pos;
                deleteAtPos(head, pos);
                break;
            case 7:
                display(head);
                break;
            case 0:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while(choice != 0);

    cleanup(head);
    return 0;
}
