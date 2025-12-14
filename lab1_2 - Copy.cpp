#include <iostream>
#include <iomanip>
using namespace std;

void magicSquare(int n) {
    // Dynamic 2D array allocation
    int **arr = new int*[n];
    for(int i = 0; i < n; ++i)
        arr[i] = new int[n];

    int con = n * n;
    // Odd order magic square (Siamese method)
    if (n % 2 != 0) {
        // Initialize all cells to 0
        for(int x = 0; x < n; x++)
            for(int y = 0; y < n; y++)
                arr[x][y] = 0;

        int i = n / 2, j = n - 1;
        for(int num = 1; num <= con; num++) {
            arr[i][j] = num;
            int newi = i - 1, newj = j + 1;
            if(newi < 0 && newj == n) {
                i = 0;
                j = n - 2;
            }
            else {
                if(newi < 0)
                    newi = n - 1;
                if(newj == n)
                    newj = 0;
                if(arr[newi][newj] != 0) {
                    i += 1;
                    j -= 2;
                }
                else {
                    i = newi;
                    j = newj;
                }
            }
        }
    }
    // Doubly even order (n%4==0)
    else if(n % 4 == 0) {
        int num = 1;
        for(int i = 0; i < n; i++)
            for(int j = 0; j < n; j++)
                arr[i][j] = num++;
        for(int i = 0; i < n; i++)
            for(int j = 0; j < n; j++)
                if( ((i % 4 == j % 4) || ((i + j) % 4 == 3)) )
                    arr[i][j] = (n * n + 1) - arr[i][j];
    }
    // Singly even order magic squares are not handled.

    // Print magic square
    for(int x = 0; x < n; x++) {
        for(int y = 0; y < n; y++) {
            cout << setw(4) << arr[x][y];
        }
        cout << endl;
    }

    // Free memory
    for(int i = 0; i < n; ++i)
        delete[] arr[i];
    delete[] arr;
}

int main() {
    int n;
    cout << "Enter the value of n: ";
    cin >> n;
    if(n == 0 || n == 1) {
        cout << "Magic square of these orders does not exist" << endl;
        return 0;
    }
    cout << "Magic square in " << n << " x " << n << " matrix:" << endl;
    magicSquare(n);
    return 0;
}
