#include <iostream>
using namespace std;

const int limit = 100;

void swap(int &x, int &y) {
    int temp = x;
    x = y;
    y = temp;
}

void MaxHeap(int arr[], int i) {

    while (i > 0) {

        if (arr[i] > arr[(i-1)/2]) {
            swap(arr[i], arr[(i-1)/2]);
        }
        else {
            break;
        }

        i = (i-1)/2;
    }
}

void MinHeap(int arr[], int i) {

    while (i > 0) {

        if (arr[i] < arr[(i-1)/2]) {
            swap(arr[i], arr[(i-1)/2]);
        }
        else {
            break;
        }

        i = (i-1)/2;
    }
}

int main() {

    int arr[limit];
    int n;
    int choice;

    cout << "Enter array size: ";
    cin >> n;

    if (n <= 0 || n > limit) {
        cout << "Invalid array size";
        return 0;
    }

    cout << "Enter array elements: ";

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << endl << "0. Min Heap";
    cout << endl << "1. Max Heap";

    cout << endl << "Enter choice: ";
    cin >> choice;

    if (choice == 0) {

        for (int i = 1; i < n; i++) {
            MinHeap(arr, i);
        }
    }

    else if (choice == 1) {

        for (int i = 1; i < n; i++) {
            MaxHeap(arr, i);
        }
    }

    else {
        cout << "Invalid choice";
        return 0;
    }

    cout << endl << "Heap: ";

    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }

    return 0;
}
