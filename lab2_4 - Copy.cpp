#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int marks;
    int roll_no; // will be assigned after sorting
};

// Bubble Sort (Descending order of marks)
void bubbleSort(Student arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        cout << "\nPass " << i + 1 << ":\n";
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].marks < arr[j + 1].marks) {
                swap(arr[j], arr[j + 1]);
            }
        }

        // Print array after each pass
        for (int k = 0; k < n; k++) {
            cout << arr[k].name << "(" << arr[k].marks << ")";
        }
        cout << endl;
    }
}

int main() {
    system("cls");
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student arr[n];

    cout << "Enter student name and marks:\n";
    for (int i = 0; i < n; i++) {
        cin >> arr[i].name >> arr[i].marks;
    }

    bubbleSort(arr, n);

    // Assign roll numbers
    for (int i = 0; i < n; i++) {
        arr[i].roll_no = i + 1; // topper gets roll no. 1
    }
    cout << "--------------------------------\n";
    cout << "\nFinal Roll Numbers assigned:\n";
    cout << "Roll_No\tName\tMarks\n";
    for (int i = 0; i < n; i++) {
        cout << arr[i].roll_no << "\t" << arr[i].name << "\t" << arr[i].marks << endl;
    }

    return 0;
}