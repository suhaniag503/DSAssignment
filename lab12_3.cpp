#include <iostream>
using namespace std;

const int TABLE_SIZE = 10;
const int EMPTY = -1;

struct Faculty {
    int facultyID;
    char name[50];
    char department[30];
};

void manual_strcpy(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

int digit_count(long n) {
    if (n == 0) return 1;
    int count = 0;
    while (n) {
        count++;
        n /= 10;
    }
    return count;
}

// Get middle two digits (manual, for up to 10 digits)
int get_middle_two_digits(long sq) {
    int d = digit_count(sq);
    int digits[20], idx = 0;
    long temp = sq;
    while (temp) {
        digits[idx++] = temp % 10; // store reverse order
        temp /= 10;
    }
    if (d < 2) return (int)sq;
    int mid = d / 2 - 1;
    int m1 = (mid + 1 < idx) ? digits[mid + 1] : 0;
    int m0 = (mid < idx) ? digits[mid] : 0;
    return m1 * 10 + m0;
}

class HashTable {
private:
    Faculty table[TABLE_SIZE];
    bool occupied[TABLE_SIZE];
public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i) {
            table[i].facultyID = EMPTY;
            table[i].name[0] = '\0';
            table[i].department[0] = '\0';
            occupied[i] = false;
        }
    }

    int hashFunction(int key) {
        long sq = (long)key * (long)key;
        int midVal = get_middle_two_digits(sq);
        return midVal % TABLE_SIZE;
    }

    void insertRecord(int facultyID, const char* name, const char* dept) {
        int idx = hashFunction(facultyID);
        int startIdx = idx;
        while (occupied[idx]) {
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) {
                cout << "Hash Table full! Cannot insert faculty record.\n";
                return;
            }
        }
        table[idx].facultyID = facultyID;
        manual_strcpy(table[idx].name, name);
        manual_strcpy(table[idx].department, dept);
        occupied[idx] = true;
        cout << "Faculty " << name << " inserted at index " << idx << ".\n";
    }

    void display() {
        cout << "\nFaculty Hash Table:\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            if (occupied[i])
                cout << i << ": ID=" << table[i].facultyID << ", Name=" << table[i].name << ", Dept=" << table[i].department << endl;
            else
                cout << i << ": EMPTY\n";
        }
    }

    void searchRecord(int facultyID) {
        int idx = hashFunction(facultyID);
        int startIdx = idx;
        while (occupied[idx]) {
            if (table[idx].facultyID == facultyID) {
                cout << "Found: ID " << table[idx].facultyID << ", Name: " << table[idx].name << ", Dept: " << table[idx].department << endl;
                return;
            }
            idx = (idx + 1) % TABLE_SIZE;
            if (idx == startIdx) break;
        }
        cout << "Faculty with ID " << facultyID << " not found.\n";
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
        cin.ignore();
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
                ht.searchRecord(facultyID);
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
