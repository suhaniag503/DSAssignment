#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;
};

class DoublyList {
    Node* head;
    Node* tail;
public:
    DoublyList() : head(nullptr), tail(nullptr) {}

    // Insert at end (MSB to LSB)
    void insertEnd(int bit) {
        Node* n = new Node{bit, nullptr, nullptr};
        if (!head) head = tail = n;
        else {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
    }

    // Insert at beginning (for LSB inserts, as needed)
    void insertFront(int bit) {
        Node* n = new Node{bit, nullptr, nullptr};
        if (!head) head = tail = n;
        else {
            n->next = head;
            head->prev = n;
            head = n;
        }
    }

    // Display from head to tail (MSB to LSB)
    void display() const {
        if (!head) { cout << "Empty\n"; return; }
        Node* temp = head;
        while (temp) {
            cout << temp->data;
            temp = temp->next;
        }
        cout << '\n';
    }

    // Copy constructor
    DoublyList(const DoublyList& other) : head(nullptr), tail(nullptr) {
        Node* curr = other.head;
        while (curr) {
            insertEnd(curr->data);
            curr = curr->next;
        }
    }

    // Assignment operator
    DoublyList& operator=(const DoublyList& other) {
        if (this == &other) return *this;
        reset();
        Node* curr = other.head;
        while (curr) {
            insertEnd(curr->data);
            curr = curr->next;
        }
        return *this;
    }

    // Reset the list
    void reset() {
        Node* curr = head;
        while (curr) {
            Node* tmp = curr;
            curr = curr->next;
            delete tmp;
        }
        head = tail = nullptr;
    }

    // Destructor
    ~DoublyList() { reset(); }

    // 1's complement (return new list)
    DoublyList onesComplement() const {
        DoublyList res;
        Node* curr = head;
        while (curr) {
            res.insertEnd(1 - curr->data);
            curr = curr->next;
        }
        return res;
    }

    // 2's complement (return new list)
    DoublyList twosComplement() const {
        DoublyList oneComp = onesComplement();
        // Add 1 from LSB
        Node* temp = oneComp.tail;
        int carry = 1;
        while (temp) {
            int sum = temp->data + carry;
            temp->data = sum % 2;
            carry = sum / 2;
            temp = temp->prev;
        }
        // If carry is left, insert at beginning
        if (carry)
            oneComp.insertFront(1);
        return oneComp;
    }

    // Static function to add two lists (return new list)
    static DoublyList add(const DoublyList &a, const DoublyList &b) {
        DoublyList res;
        Node *p = a.tail, *q = b.tail;
        int carry = 0;
        while (p || q || carry) {
            int sum = carry;
            if (p) { sum += p->data; p = p->prev; }
            if (q) { sum += q->data; q = q->prev; }
            res.insertFront(sum % 2);
            carry = sum / 2;
        }
        return res;
    }
};

int main() {
    DoublyList num1, num2, sum;
    string bin;
    int choice;

    do {
        cout << "\nMenu:\n";
        cout << "1. Enter first binary number\n";
        cout << "2. Display 1's and 2's complements of the first number\n";
        cout << "3. Enter second binary number\n";
        cout << "4. Add the two binary numbers\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
        case 1:
            cout << "Enter binary number (e.g., 10110): ";
            cin >> bin;
            num1.reset();
            for (char c : bin)
                num1.insertEnd(c - '0');
            cout << "Binary number stored: ";
            num1.display();
            break;
        case 2: {
            cout << "Original number: ";
            num1.display();
            auto ones = num1.onesComplement();
            cout << "1's complement: ";
            ones.display();
            auto twos = num1.twosComplement();
            cout << "2's complement: ";
            twos.display();
            break;
        }
        case 3:
            cout << "Enter second binary number: ";
            cin >> bin;
            num2.reset();
            for (char c : bin)
                num2.insertEnd(c - '0');
            cout << "Second binary number stored: ";
            num2.display();
            break;
        case 4: {
            cout << "First number : ";
            num1.display();
            cout << "Second number: ";
            num2.display();
            sum = DoublyList::add(num1, num2);
            cout << "Sum          : ";
            sum.display();
            break;
        }
        case 0:
            cout << "Exiting.\n";
            break;
        default:
            cout << "Invalid choice. Try again.\n";
        }
    } while(choice != 0);

    return 0;
}
