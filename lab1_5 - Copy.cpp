#include <iostream>
using namespace std;

void createMatrix(int mat[20][20], int &rows, int &cols) {
    cout << "Enter number of rows and columns: ";
    cin >> rows >> cols;
    cout << "Enter elements:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> mat[i][j];
        }
    }
}

int compress(int mat[20][20], int rows, int cols, int sparse[20][3]) {
    int k = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (mat[i][j] != 0) {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = mat[i][j];
                k++;
            }
        }
    }
    return k;
}

void printSparse(int sparse[20][3], int terms, string label) {
    cout << "\n" << label << " (row col value):\n";
    for (int i = 0; i < terms; i++) {
        cout << sparse[i][0] << "  " << sparse[i][1] << "  " << sparse[i][2] << "\n";
    }
}

void fastTranspose(int a[20][3], int b[20][3], int rows, int cols, int terms) {
    int count[20] = {0}, index[20] = {0};
    for (int i = 0; i < terms; i++)
        count[a[i][1]]++;
    index[0] = 0;
    for (int i = 1; i < cols; i++)
        index[i] = index[i - 1] + count[i - 1];
    for (int i = 0; i < terms; i++) {
        int col = a[i][1];
        int pos = index[col]++;
        b[pos][0] = a[i][1];
        b[pos][1] = a[i][0];
        b[pos][2] = a[i][2];
    }
}

int main() {
    int mat[20][20], rows, cols;
    int sparse[20][3], trans[20][3];
    int terms = 0;
    int choice;

    while (true) {
        cout << "\nMenu:\n1. Input Matrix\n2. Display Sparse Form\n3. Fast Transpose\n4. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1:
                createMatrix(mat, rows, cols);
                terms = compress(mat, rows, cols, sparse);
                cout << "Matrix converted to sparse form.\n";
                break;
            case 2:
                if (terms == 0) cout << "Sparse matrix not created yet.\n";
                else printSparse(sparse, terms, "Sparse Matrix");
                break;
            case 3:
                if (terms == 0) cout << "Sparse matrix not created yet.\n";
                else {
                    fastTranspose(sparse, trans, rows, cols, terms);
                    printSparse(trans, terms, "Fast Transpose");
                }
                break;
            case 4:
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}
