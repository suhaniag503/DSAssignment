#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;

struct Faculty {
    int facultyID;
    char name[50];
    char department[30];
    Faculty* next; // For chaining
};

class HashTable {
    Faculty* table[TABLE_SIZE];
public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i)
            table[i] = NULL;
    }

    int hashFunction(int facultyID) {
        return facultyID % TABLE_SIZE; // 'divide' hash
    }

    void insertRecord(int facultyID, const char* name, const char* dept) {
        int idx = hashFunction(facultyID);
        Faculty* newFaculty = new Faculty;
        newFaculty->facultyID = facultyID;
        strcpy(newFaculty->name, name);
        strcpy(newFaculty->department, dept);
        newFaculty->next = NULL;

        // Insert at its actual hash slot if empty or if slot's chain is for keys with same hash
        if (table[idx] == NULL) {
            table[idx] = newFaculty;
            cout << "Faculty " << name << " inserted at index " << idx << endl;
        } else {
            // Chaining without replacement: insert at end of linked list for hash slot
            Faculty* temp = table[idx];
            while (temp->next != NULL) temp = temp->next;
            temp->next = newFaculty;
            cout << "Faculty " << name << " chained at index " << idx << endl;
        }
    }

    Faculty* searchRecord(int facultyID) {
        int idx = hashFunction(facultyID);
        Faculty* temp = table[idx];
        while (temp) {
            if (temp->facultyID == facultyID)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void display() {
        cout << "\nFaculty Hash Table (Linear Probing with Chaining No Replacement):\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << i << ": ";
            Faculty* temp = table[i];
            if (!temp) cout << "EMPTY";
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
