#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node(int d) : data(d), next(nullptr) {}
};

void insertEnd(Node*& head, int data) {
    Node* n = new Node(data);
    if (!head) {
        head = n;
        return;
    }
    Node* temp = head;
    while (temp->next) temp = temp->next;
    temp->next = n;
}

void display(Node* head) {
    while (head) {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

// Core function for splitting
void FrontBackSplit(Node* source, Node*& front, Node*& back) {
    front = nullptr; back = nullptr;
    if (!source) return;             // Empty list
    if (!source->next) {             // Only 1 node
        front = source;
        return;
    }
    // Use slow/fast pointers
    Node* slow = source;
    Node* fast = source->next;
    while (fast) {
        fast = fast->next;
        if (fast) {
            slow = slow->next;
            fast = fast->next;
        }
    }
    front = source;
    back = slow->next;
    slow->next = nullptr;
}

void cleanup(Node*& head) {
    while (head) {
        Node* t = head;
        head = head->next;
        delete t;
    }
}

int main() {
    Node* head = nullptr;
    int n, val;
    cout << "Enter the number of elements in the list: ";
    cin >> n;
    cout << "Enter elements:\n";
    for(int i = 0; i < n; ++i) {
        cin >> val;
        insertEnd(head, val);
    }

    cout << "Original List: ";
    display(head);

    Node *front = nullptr, *back = nullptr;
    FrontBackSplit(head, front, back);

    cout << "Front List: ";
    display(front);
    cout << "Back List: ";
    display(back);

    // Cleanup both lists
    cleanup(front);
    cleanup(back);
    return 0;
}
