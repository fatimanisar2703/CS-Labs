
#include <iostream>
using namespace std;

const int limit = 100;

void swap(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}

void Ascending(int arr[][limit], int rows, int cols, int row) {
    for (int i = 0; i < cols - 1; i++) {
        for (int j = 0; j < cols - i - 1; j++) {
            if (arr[row][j] > arr[row][j+1]) {
                for (int k = 0; k < rows; k++) {
                    swap(arr[k][j], arr[k][j+1]);
                }
            }
        }
    }
}

void Descending(int arr[][limit], int rows, int cols, int row) {
    for (int i = 0; i < cols - 1; i++) {
        for (int j = 0; j < cols - i - 1; j++) {
            if (arr[row][j] < arr[row][j+1]) {
                for (int k = 0; k < rows; k++) {
                    swap(arr[k][j], arr[k][j+1]);
                }
            }
        }
    }
}

int main() {

    int arr[limit][limit];
    int rows, cols;
    int row, choice;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    if (rows <= 0 || rows > limit ||
        cols <= 0 || cols > limit) {

        cout << "Invalid dimensions";
        return 0;
    }

    cout << "Enter array elements:" << endl;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            cin >> arr[i][j];
        }
    }

    cout << "Enter row index for sorting: ";
    cin >> row;

    if (row < 0 || row >= rows) {
        cout << "Invalid row index";
        return 0;
    }

    cout << endl << "0. Ascending";
    cout << endl << "1. Descending";

    cout << endl << "Enter choice: ";
    cin >> choice;

    if (choice == 0) {
        Ascending(arr, rows, cols, row);
    }

    else if (choice == 1) {
        Descending(arr, rows, cols, row);
    }

    else {
        cout << "Invalid choice";
        return 0;
    }

    cout << endl << "Sorted array:" << endl;

    for (int i = 0; i < rows; i++) {

        for (int j = 0; j < cols; j++) {

            cout << arr[i][j] << " ";
        }

        cout << endl;
    }

    return 0;
}