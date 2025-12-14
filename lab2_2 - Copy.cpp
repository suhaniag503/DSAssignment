#include <iostream>
#include <string>
using namespace std;

struct Student 
{
    string name;
    int rollno;
    int total_marks;
};

// Display function
void display(Student s[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "Details of student " << i + 1 << ":" << endl;
        cout << "Name: " << s[i].name << endl;
        cout << "Roll No: " << s[i].rollno << endl;
        cout << "Total Marks: " << s[i].total_marks << endl;
        cout << "-------------------------------" << endl;
    }
}

// Bubble Sort with swap count
void bubblesort(Student s[], int n)
{
    int swapcount = 0;
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (s[j].rollno > s[j + 1].rollno)
            {
                swap(s[j], s[j + 1]);
                swapcount++;
            }
        }
    }
    cout << "_______________________________" << endl;
    cout << "No. of swaps for bubble sort: " << swapcount << endl;
}

// Partition function with swap count passed by reference
int partition(Student s[], int low, int high, int &swapcount)
{
    int pivot = s[high].rollno;
    int i = low - 1;
    for (int j = low; j <= high - 1; j++)
    {
        if (s[j].rollno < pivot)
        {
            i++;
            swap(s[i], s[j]);
            swapcount++;
        }
    }
    swap(s[i + 1], s[high]);
    swapcount++;
    return i + 1;
}

// Quicksort with swap count passed by reference
void quicksort(Student s[], int low, int high, int &swapcount)
{
    if (low < high)
    {
        int pivot = partition(s, low, high, swapcount);
        quicksort(s, low, pivot - 1, swapcount);
        quicksort(s, pivot + 1, high, swapcount);
    }
}

int main()
{
    system("cls");
    int n;
    cout << "\nEnter the no. of students: ";
    cin >> n;
    Student s[n];

    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter the details of student " << i + 1 << ":" << endl;
        cout << "Name: ";
        cin >> s[i].name;
        cout << "Roll No: ";
        cin >> s[i].rollno;
        cout << "Total Marks: ";
        cin >> s[i].total_marks;
    }

    // Bubble Sort
    bubblesort(s, n);
    cout << "\n--------------------------------";
    cout << "\nSorted list of students by bubble sort:\n";
    display(s, n);

    // Quick Sort
    int quickSwapCount = 0;
    quicksort(s, 0, n - 1, quickSwapCount);
    cout << "\n--------------------------------";
    cout << "\nSorted list of students by quick sort:\n";
    display(s, n);
    cout << "No. of swaps for quick sort: " << quickSwapCount << endl;

    return 0;
}
