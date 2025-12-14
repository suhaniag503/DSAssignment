#include <iostream>
using namespace std;

const int TABLE_SIZE = 10;
const int EMPTY = -1;

class HashTable {
    int table[TABLE_SIZE];
public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i)
            table[i] = EMPTY;
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insert(int key) {
        int idx = hashFunction(key);
        int startIdx = idx;
        while (table[idx] != EMPTY) {
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) {
                cout << "Hash table is full, cannot insert key " << key << "!\n";
                return;
            }
        }
        table[idx] = key;
        cout << "Inserted key " << key << " at index " << idx << endl;
    }

    int search(int key) {
        int idx = hashFunction(key);
        int startIdx = idx;
        while (table[idx] != EMPTY) {
            if (table[idx] == key)
                return idx;
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) break;
        }
        return -1; // not found
    }

    void display() {
        cout << "\nHash Table:\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i] == EMPTY)
                cout << i << ": EMPTY" << endl;
            else
                cout << i << ": " << table[i] << endl;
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
                    int idx = ht.search(key);
                    if (idx != -1)
                        cout << key << " found at index " << idx << endl;
                    else
                        cout << key << " not found in hash table." << endl;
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
