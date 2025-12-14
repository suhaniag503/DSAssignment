#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;
const int EMPTY = -1;

struct Faculty {
    int facultyID;
    char name[50];
    char department[30];
};

class HashTable {
public:
    Faculty table[TABLE_SIZE];
    bool occupied[TABLE_SIZE];

    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i].facultyID = EMPTY;
            occupied[i] = false;
            table[i].name[0] = '\0';
            table[i].department[0] = '\0';
        }
    }

    int hashFunction(int facultyID) {
        return facultyID % TABLE_SIZE;
    }

    void insertRecord(int facultyID, const char* name, const char* dept) {
        int idx = hashFunction(facultyID);
        int startIdx = idx;
        while (occupied[idx]) {
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) {
                cout << "Hash Table is full! Cannot insert faculty record.\n";
                return;
            }
        }
        table[idx].facultyID = facultyID;
        strcpy(table[idx].name, name);
        strcpy(table[idx].department, dept);
        occupied[idx] = true;
        cout << "Faculty " << name << " inserted at index " << idx << endl;
    }

    int searchRecord(int facultyID) {
        int idx = hashFunction(facultyID);
        int startIdx = idx;
        while (occupied[idx]) {
            if (table[idx].facultyID == facultyID)
                return idx;
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) break;
        }
        return -1;
    }

    void display() {
        cout << "\nFaculty Hash Table (Linear Probing):\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (occupied[i])
                cout << i << ": ID=" << table[i].facultyID << " Name=" << table[i].name << " Dept=" << table[i].department << endl;
            else
                cout << i << ": EMPTY\n";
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
                    int idx = ht.searchRecord(facultyID);
                    if (idx != -1)
                        cout << "Found: ID " << ht.table[idx].facultyID << ", Name " << ht.table[idx].name << ", Dept " << ht.table[idx].department << endl;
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
