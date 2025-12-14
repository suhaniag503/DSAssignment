#include <iostream>
using namespace std;

const int TABLE_SIZE = 10;
const int EMPTY = -1;

struct Student {
    int rollNo;
    char name[50];
    char branch[30];
    bool occupied; // true if record exists, false otherwise
};

void manual_strcpy(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

class HashTable {
    Student table[TABLE_SIZE];
public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i].rollNo = EMPTY;
            table[i].name[0] = '\0';
            table[i].branch[0] = '\0';
            table[i].occupied = false;
        }
    }

    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

    void insertRecord(int rollNo, const char *name, const char *branch) {
        int idx = hashFunction(rollNo);
        int startIdx = idx;
        while (table[idx].occupied && table[idx].rollNo != EMPTY && table[idx].rollNo != rollNo) {
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) {
                cout << "Hash Table full! Cannot insert student record.\n";
                return;
            }
        }
        table[idx].rollNo = rollNo;
        manual_strcpy(table[idx].name, name);
        manual_strcpy(table[idx].branch, branch);
        table[idx].occupied = true;
        cout << "Student " << name << " inserted at index " << idx << ".\n";
    }

    void searchRecord(int rollNo) {
        int idx = hashFunction(rollNo);
        int startIdx = idx;
        while (table[idx].occupied) {
            if (table[idx].rollNo == rollNo) {
                cout << "Found: Roll No " << table[idx].rollNo << ", Name: " << table[idx].name << ", Branch: " << table[idx].branch << endl;
                return;
            }
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) break;
        }
        cout << "Student with Roll No " << rollNo << " not found.\n";
    }

    void deleteRecord(int rollNo) {
        int idx = hashFunction(rollNo);
        int startIdx = idx;
        while (table[idx].occupied) {
            if (table[idx].rollNo == rollNo) {
                table[idx].rollNo = EMPTY;
                table[idx].name[0] = '\0';
                table[idx].branch[0] = '\0';
                table[idx].occupied = false;
                cout << "Student record deleted.\n";
                return;
            }
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) break;
        }
        cout << "Student with Roll No " << rollNo << " not found.\n";
    }

    void display() {
        cout << "\nStudent Hash Table:\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (table[i].occupied && table[i].rollNo != EMPTY)
                cout << i << ": Roll No=" << table[i].rollNo << ", Name=" << table[i].name << ", Branch=" << table[i].branch << endl;
            else
                cout << i << ": EMPTY\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice, rollNo;
    char name[50], branch[30];

    do {
        cout << "\n==== Student Hash Table Menu ====\n";
        cout << "1. Insert Student Record\n2. Search by Roll No\n3. Delete Student Record\n4. Display All Records\n5. Exit\nEnter your choice: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1:
                cout << "Enter Roll No: ";
                cin >> rollNo;
                cin.ignore();
                cout << "Enter Name: ";
                cin.getline(name, 50);
                cout << "Enter Branch: ";
                cin.getline(branch, 30);
                ht.insertRecord(rollNo, name, branch);
                break;
            case 2:
                cout << "Enter Roll No to search: ";
                cin >> rollNo;
                ht.searchRecord(rollNo);
                break;
            case 3:
                cout << "Enter Roll No to delete: ";
                cin >> rollNo;
                ht.deleteRecord(rollNo);
                break;
            case 4:
                ht.display();
                break;
            case 5:
                cout << "Exiting program.\n"; break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
