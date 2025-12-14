#include <iostream>
using namespace std;

const int TABLE_SIZE = 10;

struct Node {
    int key;
    Node* next;
};

class HashTable {
    Node* table[TABLE_SIZE];
public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i)
            table[i] = NULL;
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insert(int key) {
        int idx = hashFunction(key);
        Node* newNode = new Node;
        newNode->key = key;
        newNode->next = table[idx];
        table[idx] = newNode;
        cout << "Inserted key " << key << " at index " << idx << endl;
    }

    Node* search(int key) {
        int idx = hashFunction(key);
        Node* temp = table[idx];
        while (temp != NULL) {
            if (temp->key == key)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void display() {
        cout << "\nHash Table (Linked Lists for Collision Resolution):\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << i << ": ";
            Node* temp = table[i];
            if (!temp) cout << "EMPTY";
            while (temp != NULL) {
                cout << temp->key;
                if (temp->next) cout << " -> ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, key;

    do {
        cout << "\n==== Hash Table Menu ====\n";
        cout << "1. Insert\n2. Search\n3. Display\n4. Exit\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter key to insert: ";
                cin >> key;
                ht.insert(key);
                break;
            case 2:
                cout << "Enter key to search: ";
                cin >> key;
                {
                    Node* result = ht.search(key);
                    if (result)
                        cout << key << " found in hash table.\n";
                    else
                        cout << key << " not found in hash table.\n";
                }
                break;
            case 3:
                ht.display();
                break;
            case 4:
                cout << "Exiting program.\n"; break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
