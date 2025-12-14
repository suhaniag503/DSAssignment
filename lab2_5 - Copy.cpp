#include <iostream>
using namespace std;

struct Employee 
{
    char name[50];
    float height;
    float weight;
    float avg;

    void compute_avg() 
    {
        avg = (height + weight) / 2.0;
    }
};

void printEmployees(Employee arr[], int n) 
{
    cout << "Name\tHeight\tWeight\tAverage\n";
    for (int i = 0; i < n; i++) 
    {
        cout << arr[i].name << "\t" << arr[i].height <<"cm"<< "\t" << arr[i].weight <<"kg"<< "\t" << arr[i].avg << endl;
    }
    cout << endl;
}

// Selection Sort
void selectionSort(Employee arr[], int n) 
{
    for(int i = 0; i < n-1; i++) 
    {
        int min_idx = i;
        for(int j = i+1; j < n; j++) 
        {
            if(arr[j].avg < arr[min_idx].avg)
                min_idx = j;
        }
        Employee temp = arr[i];
        arr[i] = arr[min_idx];
        arr[min_idx] = temp;
    }
}

// Merge function for Merge Sort
void merge(Employee arr[], int l, int m, int r) 
{
    int n1 = m - l + 1;
    int n2 = r - m;
    Employee L[100], R[100]; // Assuming max 100 employees

    for(int i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for(int j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while(i < n1 && j < n2) 
    {
        if(L[i].avg <= R[j].avg)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while(i < n1)
        arr[k++] = L[i++];
    while(j < n2)
        arr[k++] = R[j++];
}

// Merge Sort
void mergeSort(Employee arr[], int l, int r)
{
    if(l < r) 
    {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m+1, r);
        merge(arr, l, m, r);
    }
}

int main() 
{
    int n;
    cout << "Enter number of employees: ";
    cin >> n;
    Employee arr[50];

    for(int i = 0; i < n; i++) 
    {
        cout << "Enter name for employee " << i+1 << ": ";
        cin >> arr[i].name;
        cout << "Enter height (in cm): ";
        cin >> arr[i].height;
        cout << "Enter weight (in kg): ";
        cin >> arr[i].weight;
        arr[i].compute_avg();
    }

    cout<<"------------------------------------------"<<endl;
    cout << "\nEmployees before sorting:\n";
    printEmployees(arr, n);

    // Selection Sort
    Employee arrSel[100];
    for(int i = 0; i < n; i++) 
        arrSel[i] = arr[i];
    selectionSort(arrSel, n);
    cout<<"------------------------------------------"<<endl;
    cout << "Employees sorted by Selection Sort:\n";
    printEmployees(arrSel, n);

    // Merge Sort
    Employee arrMerge[100];
    for(int i = 0; i < n; i++) 
        arrMerge[i] = arr[i];
    mergeSort(arrMerge, 0, n-1);
    cout<<"------------------------------------------"<<endl;
    cout << "Employees sorted by Merge Sort:\n";
    printEmployees(arrMerge, n);

    cout<<"------------------------------------------"<<endl;
    cout << "TIME COMPLEXITY ANALYSIS"<<endl;
    cout << "Selection Sort: O(n^2)"<<endl;
    cout << "Merge Sort: O(n log n)"<<endl;
    cout << "CONCLUSION: Merge Sort is faster than selection sort"<<endl;

    return 0;
}
