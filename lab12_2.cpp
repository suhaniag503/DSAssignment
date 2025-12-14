#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;
const int EMPTY = -1;

struct Faculty {
    int facultyID;
    char name[50];
    char department[30];
    Faculty* next;
};

class HashTable {
    Faculty* table[TABLE_SIZE];
public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i)
            table[i] = NULL;
    }

    int hashFunction(int facultyID) {
        return facultyID % TABLE_SIZE;
    }

    void insertRecord(int facultyID, const char* name, const char* dept) {
        int idx = hashFunction(facultyID);

        // Case 1: Slot empty, insert directly
        if (table[idx] == NULL) {
            Faculty* f = new Faculty;
            f->facultyID = facultyID;
            strcpy(f->name, name);
            strcpy(f->department, dept);
            f->next = NULL;
            table[idx] = f;
            cout << "Faculty " << name << " inserted at index " << idx << endl;
            return;
        }

        // Case 2: The slot at idx contains a key that does NOT belong there
        int existingHash = hashFunction(table[idx]->facultyID);
        if (existingHash != idx) {
            // Find new place for the existing record
            Faculty* displaced = table[idx];
            int newidx = idx;
            do {
                newidx = (newidx + 1) % TABLE_SIZE;
            } while (table[newidx] != NULL && newidx != idx);

            if (table[newidx] != NULL) {
                cout << "Hash table is full! Cannot insert record.\n";
                return;
            }

            table[newidx] = displaced;

            // Now, insert new faculty at 'idx'
            Faculty* f = new Faculty;
            f->facultyID = facultyID;
            strcpy(f->name, name);
            strcpy(f->department, dept);
            f->next = NULL;
            table[idx] = f;

            cout << "Collision with replacement: Faculty " << f->name << " inserted at index " << idx << ", displaced record moved to " << newidx << endl;
            return;
        }

        // Case 3: The slot at idx contains one or more chains (record with same hash)
        // insert at end of the chain at the correct hash slot
        Faculty* temp = table[idx];
        while (temp->next != NULL) temp = temp->next;

        Faculty* f = new Faculty;
        f->facultyID = facultyID;
        strcpy(f->name, name);
        strcpy(f->department, dept);
        f->next = NULL;
        temp->next = f;
        cout << "Faculty " << f->name << " chained at index " << idx << endl;
    }

    Faculty* searchRecord(int facultyID) {
        int idx = hashFunction(facultyID);
        Faculty* temp = table[idx];
        while (temp) {
            if (temp->facultyID == facultyID)
                return temp;
            temp = temp->next;
        }
        // If not in chain, do linear probing (for replaced records)
        int probe = idx;
        do {
            if (table[probe] && table[probe]->facultyID == facultyID)
                return table[probe];
            probe = (probe + 1) % TABLE_SIZE;
        } while (probe != idx);
        return NULL;
    }

    void display() {
        cout << "\nFaculty Hash Table (Linear Probing with Chaining With Replacement):\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << i << ": ";
            Faculty* temp = table[i];
            if (!temp) { cout << "EMPTY"; }
            while (temp) {
                cout << "[ID: " << temp->facultyID << ", Name: " << temp->name << ", Dept: " << temp->department << "]";
                if (temp->next) cout << " -> ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, facultyID;
    char name[50], department[30];

    do {
        cout << "\n==== Faculty Hash Table Menu ====\n";
        cout << "1. Insert Faculty Record\n2. Search by Faculty ID\n3. Display All Records\n4. Exit\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter Faculty ID: ";
                cin >> facultyID;
                cin.ignore();
                cout << "Enter Faculty Name: ";
                cin.getline(name, 50);
                cout << "Enter Department: ";
                cin.getline(department, 30);
                ht.insertRecord(facultyID, name, department);
                break;
            case 2:
                cout << "Enter Faculty ID to search: ";
                cin >> facultyID;
                {
                    Faculty* result = ht.searchRecord(facultyID);
                    if (result)
                        cout << "Found: ID " << result->facultyID << " | Name: " << result->name << " | Dept: " << result->department << endl;
                    else
                        cout << "Faculty with ID " << facultyID << " not found.\n";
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
