#include <iostream>
#include <cstring>
using namespace std;

struct Student {
    char name[50];
    int marks;
    int rollNo;
    Student *left, *right;
};

// Insert student into BST by marks
Student* insertByMarks(Student* root, const char name[], int marks) {
    if (root == NULL) {
        Student* s = new Student;
        strcpy(s->name, name);
        s->marks = marks;
        s->rollNo = 0; // Will assign later
        s->left = s->right = NULL;
        return s;
    }
    if (marks > root->marks)
        root->right = insertByMarks(root->right, name, marks);
    else
        root->left = insertByMarks(root->left, name, marks);
    return root;
}

// Assign roll numbers (topper gets 1) via reverse inorder (max marks first)
void assignRollNumbers(Student* root, int &rollNum) {
    if (root == NULL) return;
    assignRollNumbers(root->right, rollNum);  // Right: bigger marks first
    root->rollNo = rollNum++;
    assignRollNumbers(root->left, rollNum);
}

// Display all students with marks and roll number (in any order)
void displayStudents(Student* root) {
    if (root == NULL) return;
    displayStudents(root->left);
    cout << "Name: " << root->name << ", Marks: " << root->marks << ", Roll No: " << root->rollNo << endl;
    displayStudents(root->right);
}

int main() {
    Student* root = NULL;
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 1; i <= n; ++i) {
        char name[50];
        int marks;
        cin.ignore(); // clear buffer before getline
        cout << "Enter name of student " << i << ": ";
        cin.getline(name, 50);
        cout << "Enter marks: ";
        cin >> marks;
        root = insertByMarks(root, name, marks);
    }

    int rollNum = 1;
    assignRollNumbers(root, rollNum);

    cout << "\n--- Students and Assigned Roll Numbers ---\n";
    displayStudents(root);

    return 0;
}
