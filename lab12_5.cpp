#include <iostream>
using namespace std;

const int INIT_SIZE = 10;
const int EMPTY = -1;

struct Student {
    int rollNo;
    char name[50];
    char branch[30];
    float cgpa;
    char status[20];
    char company[30];
    float package;
    bool occupied;
};

void strcopy(char dest[], const char src[]) {
    int i = 0;
    while (src[i]) { dest[i] = src[i]; i++; }
    dest[i] = '\0';
}

// First hash function: simple modulo
int hash1(int key, int size) {
    return key % size;
}
// Second hash function: R - (key % R)
int hash2(int key, int size, int R) {
    R = R < size ? R : size - 1; // Pick R < size, typically prime
    return R - (key % R);
}

class PlacementPortal {
    Student* table;
    int size, count;
    int primeR;

    void rehash() {
        int newSize = size * 2;
        int newPrime = size - 1; // For new hash2 value, pick a prime < newSize
        Student* newTable = new Student[newSize];
        for (int i = 0; i < newSize; ++i) {
            newTable[i].occupied = false;
            newTable[i].rollNo = EMPTY;
        }
        for (int i = 0; i < size; ++i) {
            if (table[i].occupied) {
                int key = table[i].rollNo;
                int idx = hash1(key, newSize);
                int step = hash2(key, newSize, newPrime);
                while (newTable[idx].occupied) {
                    idx = (idx + step) % newSize;
                }
                newTable[idx] = table[i];
            }
        }
        delete[] table;
        table = newTable;
        size = newSize;
        primeR = newPrime;
    }

public:
    PlacementPortal(int initSize=INIT_SIZE, int primeVal=7) {
        size = initSize;
        primeR = primeVal;
        table = new Student[size];
        count = 0;
        for (int i = 0; i < size; ++i) {
            table[i].occupied = false;
            table[i].rollNo = EMPTY;
        }
    }

    ~PlacementPortal() { delete[] table; }

    void insertRecord(int rollNo, const char* name, const char* branch, float cgpa, const char* status, const char* company, float package) {
        if ((float)count / size > 0.7) rehash(); // Rehash on high load factor

        int idx = hash1(rollNo, size);
        int step = hash2(rollNo, size, primeR);
        int origIdx = idx;
        while (table[idx].occupied && table[idx].rollNo != rollNo) {
            idx = (idx + step) % size;
            if (idx == origIdx) {
                cout << "Hash Table full! Cannot insert record.\n";
                return;
            }
        }
        table[idx].rollNo = rollNo;
        strcopy(table[idx].name, name);
        strcopy(table[idx].branch, branch);
        table[idx].cgpa = cgpa;
        strcopy(table[idx].status, status);
        strcopy(table[idx].company, company);
        table[idx].package = package;
        table[idx].occupied = true;
        count++;
        cout << "Student " << name << " inserted/updated at index " << idx << ".\n";
    }

    void searchRecord(int rollNo) {
        int idx = hash1(rollNo, size);
        int step = hash2(rollNo, size, primeR);
        int origIdx = idx;
        while (table[idx].occupied) {
            if (table[idx].rollNo == rollNo) {
                cout << "Found: Roll No=" << table[idx].rollNo << ", Name=" << table[idx].name
                     << ", Branch=" << table[idx].branch << ", CGPA=" << table[idx].cgpa
                     << ", Status=" << table[idx].status << ", Company=" << table[idx].company
                     << ", Package=" << table[idx].package << " LPA" << endl;
                return;
            }
            idx = (idx + step) % size;
            if (idx == origIdx) break;
        }
        cout << "Student with Roll No " << rollNo << " not found.\n";
    }

    void deleteRecord(int rollNo) {
        int idx = hash1(rollNo, size);
        int step = hash2(rollNo, size, primeR);
        int origIdx = idx;
        while (table[idx].occupied) {
            if (table[idx].rollNo == rollNo) {
                table[idx].rollNo = EMPTY;
                table[idx].name[0] = '\0';
                table[idx].branch[0] = '\0';
                table[idx].status[0] = '\0';
                table[idx].company[0] = '\0';
                table[idx].occupied = false;
                table[idx].cgpa = 0.0;
                table[idx].package = 0.0;
                count--;
                cout << "Student record deleted.\n";
                return;
            }
            idx = (idx + step) % size;
            if (idx == origIdx) break;
        }
        cout << "Student with Roll No " << rollNo << " not found.\n";
    }

    void display() {
        cout << "\nStudent Placement Hash Table:\n";
        for (int i = 0; i < size; ++i) {
            if (table[i].occupied)
                cout << i << ": Roll No=" << table[i].rollNo << ", Name=" << table[i].name
                     << ", Branch=" << table[i].branch << ", CGPA=" << table[i].cgpa
                     << ", Status=" << table[i].status << ", Company=" << table[i].company
                     << ", Package=" << table[i].package << endl;
            else
                cout << i << ": EMPTY\n";
        }
    }
};

int main() {
    PlacementPortal portal;
    int choice, rollNo;
    char name[50], branch[30], status[20], company[30];
    float cgpa, package;

    do {
        cout << "\n==== Placement Portal Menu ====\n";
        cout << "1. Insert/Update Record\n2. Search by Roll No\n3. Delete Record\n4. Display All Records\n5. Exit\nEnter your choice: ";
        cin >> choice;
        cin.ignore();
        switch (choice) {
            case 1:
                cout << "Enter Roll No: "; cin >> rollNo; cin.ignore();
                cout << "Enter Name: "; cin.getline(name, 50);
                cout << "Enter Branch: "; cin.getline(branch, 30);
                cout << "Enter CGPA: "; cin >> cgpa; cin.ignore();
                cout << "Enter Placement Status: "; cin.getline(status, 20);
                cout << "Enter Company Name: "; cin.getline(company, 30);
                cout << "Enter Package (LPA): "; cin >> package; cin.ignore();
                portal.insertRecord(rollNo, name, branch, cgpa, status, company, package);
                break;
            case 2:
                cout << "Enter Roll No to search: "; cin >> rollNo;
                portal.searchRecord(rollNo);
                break;
            case 3:
                cout << "Enter Roll No to delete: "; cin >> rollNo;
                portal.deleteRecord(rollNo);
                break;
            case 4:
                portal.display();
                break;
            case 5:
                cout << "Exiting program.\n"; break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
