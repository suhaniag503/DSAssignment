#include <iostream>
using namespace std;

// Structure to represent a triplet (row, column, value)
struct Triplet {
    int row;
    int col;
    int val;
};

int main() {
    int row, col, i, j, nonZero = 0;

    // Input original matrix
    cout << "Enter number of rows: ";
    cin >> row;
    cout << "Enter number of columns: ";
    cin >> col;

    int mat[row][col];
    cout << "Enter matrix elements:" << endl;
    for(i = 0; i < row; i++)
        for(j = 0; j < col; j++) {
            cin >> mat[i][j];
            if(mat[i][j] != 0)
                nonZero++;
        }

    // Create compact representation: first row for size info
    Triplet sparse[nonZero+1];
    sparse[0].row = row;
    sparse[0].col = col;
    sparse[0].val = nonZero;

    // Collect non-zero entries
    int k = 1;
    for(i = 0; i < row; i++)
        for(j = 0; j < col; j++)
            if(mat[i][j] != 0) {
                sparse[k].row = i;
                sparse[k].col = j;
                sparse[k].val = mat[i][j];
                k++;
            }

    // Display original matrix
    cout << "\nOriginal Matrix:" << endl;
    for(i = 0; i < row; i++) {
        for(j = 0; j < col; j++)
            cout << mat[i][j] << " ";
        cout << endl;
    }

    // Display compact (triplet) representation
    cout << "\nSparse Matrix - Compact Representation (row col value):" << endl;
    for(i = 0; i <= nonZero; i++)
        cout << sparse[i].row << " " << sparse[i].col << " " << sparse[i].val << endl;

    // Compute simple transpose (swap row and col in triplets)
    Triplet transpose[nonZero+1];
    transpose[0].row = sparse[0].col;
    transpose[0].col = sparse[0].row;
    transpose[0].val = sparse[0].val;

    int idx = 1;
    for(i = 1; i <= nonZero; i++) {
        transpose[idx].row = sparse[i].col;
        transpose[idx].col = sparse[i].row;
        transpose[idx].val = sparse[i].val;
        idx++;
    }

    // Display compact representation of transpose
    cout << "\nSimple Transpose - Compact Representation (row col value):" << endl;
    for(i = 0; i <= nonZero; i++)
        cout << transpose[i].row << " " << transpose[i].col << " " << transpose[i].val << endl;

    // Optionally, regenerate transpose matrix for verification
    cout << "\nTranspose Matrix:" << endl;
    int tmat[col][row];
    // Initialize transpose matrix elements to 0
    for(i = 0; i < col; i++)
        for(j = 0; j < row; j++)
            tmat[i][j] = 0;
    for(i = 1; i <= nonZero; i++)
        tmat[sparse[i].col][sparse[i].row] = sparse[i].val;
    for(i = 0; i < col; i++) {
        for(j = 0; j < row; j++)
            cout << tmat[i][j] << " ";
        cout << endl;
    }

    return 0;
}
