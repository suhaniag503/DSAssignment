#include <iostream>
using namespace std;

// Utility function to print an array
void printArray(int arr[], int n) 
{
    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Quick Sort Partition function
int partition(int arr[], int low, int high, int n) 
{
    int pivot = arr[high];
    int i = (low - 1);
    for(int j = low; j <= high - 1; j++) 
    {
        if(arr[j] < pivot) 
        {
            i++;
            // swap arr[i] and arr[j]
            int temp = arr[i]; 
            arr[i] = arr[j]; 
            arr[j] = temp;
        }
    }
    // swap arr[i+1] and arr[high] (pivot)
    int temp = arr[i+1]; arr[i+1] = arr[high]; arr[high] = temp;
    cout << "Pass: ";
    printArray(arr, n);
    return (i + 1);
}

// Recursive Quick Sort
void quickSort(int arr[], int low, int high, int n) 
{
    if(low < high) 
    {
        int pi = partition(arr, low, high, n);
        quickSort(arr, low, pi - 1, n);   // Before pi
        quickSort(arr, pi + 1, high, n);  // After pi
    }
}

// Divide and Conquer to find min and max
void findMinAndMax(int arr[], int low, int high, int &min, int &max) 
{
    if(low == high) 
    {
        // Only one element
        if(arr[low] < min) min = arr[low];
        if(arr[low] > max) max = arr[low];
    } 
    else if(high == low + 1) 
    {
        // Two elements
        if(arr[low] < arr[high]) 
        {
            if(arr[low] < min) min = arr[low];
            if(arr[high] > max) max = arr[high];
        } 
        else 
        {
            if(arr[high] < min) min = arr[high];
            if(arr[low] > max) max = arr[low];
        }
    } 
    else 
    {
        int mid = (low + high) / 2;
        findMinAndMax(arr, low, mid, min, max);
        findMinAndMax(arr, mid+1, high, min, max);
    }
}

int main() 
{
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    int arr[100]; // assuming maximum 100 students
    cout << "Enter marks of " << n << " students:\n";
    for(int i = 0; i < n; i++)
        cin >> arr[i];

    cout<<"-----------------------------"<<endl;
    cout << "Initial array:\n";
    printArray(arr, n);

    cout<<"-----------------------------"<<endl;
    cout << "Quick Sort passes:\n";
    quickSort(arr, 0, n-1, n);

    cout<<"-----------------------------"<<endl;
    cout << "Sorted marks:\n";
    printArray(arr, n);

    int min = arr[0], max = arr[0];
    findMinAndMax(arr, 0, n-1, min, max);

    cout<<"-----------------------------"<<endl;
    cout << "Minimum mark: " << min << endl;
    cout << "Maximum mark: " << max << endl;

    return 0;
}
