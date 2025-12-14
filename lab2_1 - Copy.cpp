#include <iostream>
using namespace std;

struct Student {
    char name[50];
    int rollNo;
    char year[10];      // S.Y., T.Y., B.Tech.
    char division[5];   // e.g., X, Y, Z
};

// Manual string comparison function
bool isSame(char str1[], char str2[]) {
    int i = 0;
    while(str1[i] != '\0' && str2[i] != '\0') {
        if(str1[i] != str2[i])
            return false;
        i++;
    }
    // If both strings end together, they're equal
    return str1[i] == '\0' && str2[i] == '\0';
}

int main() {
    int n, found = 0;
    cout << "Enter total number of students: ";
    cin >> n;

    Student students[n];

    // Input details
    for(int i = 0; i < n; i++) {
        cout << "\nEnter details for student " << i+1 << ":\n";
        cout << "Name: ";
        cin >> students[i].name;
        cout << "Roll No: ";
        cin >> students[i].rollNo;
        cout << "Year (S.Y./T.Y./B.Tech.): ";
        cin >> students[i].year;
        cout << "Division: ";
        cin >> students[i].division;
    }

    // Search for S.Y., division X, name XYZ, roll no 17
    for(int i = 0; i < n; i++) {
        if (isSame(students[i].year, "S.Y.") && 
            isSame(students[i].division, "X") &&
            isSame(students[i].name, "XYZ") && 
            students[i].rollNo == 17) {
            cout << "\nStudent found at position: " << i+1 << endl;
            found = 1;
            break;
        }
    }
    if (!found) {
        cout << "\nStudent not found.\n";
    }
    return 0;
}
