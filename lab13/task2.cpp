#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

struct Student {
    string name;
    int marks;
};

// Display student list
void display(Student arr[], int n) {

    for (int i = 0; i < n; i++) {

        cout << arr[i].name << " : "
             << arr[i].marks << endl;
    }
}

// Bubble Sort
void bubbleSort(Student arr[], int n,
                int& comparisons, int& swaps) {

    for (int i = 0; i < n - 1; i++) {

        for (int j = 0; j < n - i - 1; j++) {

            comparisons++;

            if (arr[j].marks < arr[j + 1].marks) {

                swap(arr[j], arr[j + 1]);
                swaps++;
            }
        }
    }
}

// Selection Sort
void selectionSort(Student arr[], int n,
                   int& comparisons, int& swaps) {

    for (int i = 0; i < n - 1; i++) {

        int maxIndex = i;

        for (int j = i + 1; j < n; j++) {

            comparisons++;

            if (arr[j].marks > arr[maxIndex].marks)
                maxIndex = j;
        }

        if (maxIndex != i) {

            swap(arr[i], arr[maxIndex]);
            swaps++;
        }
    }
}

// Insertion Sort
void insertionSort(Student arr[], int n,
                   int& comparisons, int& swaps) {

    for (int i = 1; i < n; i++) {

        int j = i;

        while (j > 0) {

            comparisons++;

            if (arr[j].marks > arr[j - 1].marks) {

                swap(arr[j], arr[j - 1]);
                swaps++;
                j--;
            }
            else {
                break;
            }
        }
    }
}

int main() {

    int n;

    cout << "Enter number of students: ";
    cin >> n;

    if (n <= 0) {

        cout << "Invalid number of students.\n";
        return 0;
    }

    // Original array and three separate copies
    Student* original = new Student[n];
    Student* bubble = new Student[n];
    Student* selection = new Student[n];
    Student* insertion = new Student[n];

    // Input student data
    for (int i = 0; i < n; i++) {

        cout << "\nEnter student name: ";
        getline(cin >> ws, original[i].name);

        cout << "Enter marks: ";
        cin >> original[i].marks;

        bubble[i] = original[i];
        selection[i] = original[i];
        insertion[i] = original[i];
    }

    cout << "\nOriginal List:\n";
    display(original, n);

    int bc = 0, bs = 0;
    int sc = 0, ss = 0;
    int ic = 0, is = 0;

    // Bubble Sort
    bubbleSort(bubble, n, bc, bs);

    cout << "\nBubble Sort:\n";
    display(bubble, n);

    cout << "Comparisons: " << bc << endl;
    cout << "Swaps: " << bs << endl;

    // Selection Sort
    selectionSort(selection, n, sc, ss);

    cout << "\nSelection Sort:\n";
    display(selection, n);

    cout << "Comparisons: " << sc << endl;
    cout << "Swaps: " << ss << endl;

    // Insertion Sort
    insertionSort(insertion, n, ic, is);

    cout << "\nInsertion Sort:\n";
    display(insertion, n);

    cout << "Comparisons: " << ic << endl;
    cout << "Swaps: " << is << endl;

    // Compare algorithms
    int leastSwaps = min(bs, min(ss, is));
    int mostComparisons = max(bc, max(sc, ic));

    cout << "\nComparison of Algorithms:\n";

    cout << "Least swaps: ";

    if (bs == leastSwaps)
        cout << "Bubble Sort ";

    if (ss == leastSwaps)
        cout << "Selection Sort ";

    if (is == leastSwaps)
        cout << "Insertion Sort ";

    cout << "\nMost comparisons: ";

    if (bc == mostComparisons)
        cout << "Bubble Sort ";

    if (sc == mostComparisons)
        cout << "Selection Sort ";

    if (ic == mostComparisons)
        cout << "Insertion Sort ";

    cout << "\nPreferred for small or nearly sorted data: "
         << "Insertion Sort\n";

    // Release allocated memory
    delete[] original;
    delete[] bubble;
    delete[] selection;
    delete[] insertion;

    return 0;
}