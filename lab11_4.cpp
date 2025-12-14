#include <iostream>
#include <cstring>
using namespace std;

const int TABLE_SIZE = 10;

struct Student {
    int rollNo;
    char name[50];
    char branch[30];
    Student* next;
};

class HashTable {
    Student* table[TABLE_SIZE];
public:
    HashTable() {
        for (int i = 0; i < TABLE_SIZE; ++i)
            table[i] = NULL;
    }

    int hashFunction(int rollNo) {
        return rollNo % TABLE_SIZE;
    }

    void insertRecord(int rollNo, const char* name, const char* branch) {
        int idx = hashFunction(rollNo);
        Student* newStudent = new Student;
        newStudent->rollNo = rollNo;
        strcpy(newStudent->name, name);
        strcpy(newStudent->branch, branch);
        newStudent->next = table[idx];
        table[idx] = newStudent;
        cout << "Inserted student " << name << " at index " << idx << endl;
    }

    Student* searchRecord(int rollNo) {
        int idx = hashFunction(rollNo);
        Student* temp = table[idx];
        while (temp != NULL) {
            if (temp->rollNo == rollNo)
                return temp;
            temp = temp->next;
        }
        return NULL;
    }

    void display() {
        cout << "\nHash Table (Student Records):\n";
        for (int i = 0; i < TABLE_SIZE; ++i) {
            cout << i << ": ";
            Student* temp = table[i];
            if (!temp) cout << "EMPTY";
            while (temp != NULL) {
                cout << "[Roll No: " << temp->rollNo << ", Name: " << temp->name << ", Branch: " << temp->branch << "]";
                if (temp->next) cout << " -> ";
                temp = temp->next;
            }
            cout << endl;
        }
    }
};

int main() {
    HashTable ht;
    int choice, rollNo;
    char name[50], branch[30];

    do {
        cout << "\n==== Student Hash Table Menu ====\n";
        cout << "1. Insert Student Record\n2. Search by Roll No\n3. Display All Records\n4. Exit\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                cout << "Enter Roll Number: ";
                cin >> rollNo;
                cin.ignore();
                cout << "Enter Name: ";
                cin.getline(name, 50);
                cout << "Enter Branch: ";
                cin.getline(branch, 30);
                ht.insertRecord(rollNo, name, branch);
                break;
            case 2:
                cout << "Enter Roll Number to Search: ";
                cin >> rollNo;
                {
                    Student* result = ht.searchRecord(rollNo);
                    if (result)
                        cout << "Found: Roll No " << result->rollNo << " | Name: " << result->name << " | Branch: " << result->branch << endl;
                    else
                        cout << "Student with Roll No " << rollNo << " not found.\n";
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
