#include <iostream>
using namespace std;


// Node of the Binary Search Tree
class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

// Task 1: Insert a value into the BST recursively.
Node* InsertElement(Node* root, int value) {
    if (root == nullptr) {
        return new Node(value);
    }

    if (value < root->data) {
        root->left = InsertElement(root->left, value);
    }
    else if (value > root->data) {
        root->right = InsertElement(root->right, value);
    }

    return root;
}

// Inorder traversal: stores keys of the BST in sorted order in arr[].
void InorderTraversal(Node* root, int arr[], int &index) {
    if (root == nullptr) {
        return;
    }

    InorderTraversal(root->left, arr, index);
    arr[index++] = root->data;
    InorderTraversal(root->right, arr, index);
}

// Task 2: Find and display the inorder predecessor and successor of 'key'
void FindPredSucc(Node* root, int key) {
    Node* pred = nullptr;
    Node* succ = nullptr;
    Node* curr = root;
    bool found = false;

    while (curr != nullptr) {
        if (key < curr->data) {
            succ = curr;
            curr = curr->left;
        }
        else if (key > curr->data) {
            pred = curr;
            curr = curr->right;
        }
        else {
            found = true;

            if (curr->right != nullptr) {
                Node* t = curr->right;
                while (t->left != nullptr) t = t->left;
                succ = t;
            }

            if (curr->left != nullptr) {
                Node* t = curr->left;
                while (t->right != nullptr) t = t->right;
                pred = t;
            }
            break;
        }
    }

    if (!found) {
        cout << "Key element not found." << endl;
        return;
    }

    cout << "Predecessor of " << key << ": ";
    if (pred != nullptr) cout << pred->data << endl;
    else cout << "None (Key is the smallest element)" << endl;

    cout << "Successor of " << key << ": ";
    if (succ != nullptr) cout << succ->data << endl;
    else cout << "None (Key is the largest element)" << endl;
}

// Task 3: Recursive range query. Prints keys in [low, high] in sorted order.
void RangeQueryRecursive(Node* root, int low, int high, int &comparisons) {
    if (root == nullptr) {
        return;
    }

    comparisons++;                       // data > low
    if (root->data > low) {
        RangeQueryRecursive(root->left, low, high, comparisons);
    }

    comparisons++;                       // data >= low
    if (root->data >= low) {
        comparisons++;                   // data <= high
        if (root->data <= high) {
            cout << root->data << " ";
        }
    }

    comparisons++;                       // data < high
    if (root->data < high) {
        RangeQueryRecursive(root->right, low, high, comparisons);
    }
}

// Task 4: Iterative range query using an explicit stack (no recursion).
void RangeQueryIterative(Node* root, int low, int high, int &comparisons) {
    Node* stack[100];
    int top = -1;
    Node* curr = root;

    while (curr != nullptr || top >= 0) {

        // Go left, but only while the left subtree can hold keys >= low
        while (curr != nullptr) {
            stack[++top] = curr;
            comparisons++;               // data > low
            if (curr->data > low) curr = curr->left;
            else curr = nullptr;
        }

        curr = stack[top--];

        comparisons++;                 
        if (curr->data >= low) {
            comparisons++;               
            if (curr->data <= high) {
                cout << curr->data << " ";
            }
        }

        // Go right only if the right subtree can hold keys <= high
        comparisons++;                 
        if (curr->data < high) curr = curr->right;
        else curr = nullptr;
    }
}

// Frees all nodes of the tree (postorder). Time: O(n)
void DeleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    DeleteTree(root->left);
    DeleteTree(root->right);
    delete root;
}

int main() {

    int elements[11] = {
        50, 30, 70, 20, 40, 60,
        80, 35, 45, 65, 85
    };
    int n = sizeof(elements) / sizeof(elements[0]);

    Node* root = nullptr;

    // Task 1: Construct BST
    for (int i = 0; i < n; i++) {
        root = InsertElement(root, elements[i]);
    }

    // Store inorder traversal (length = number of keys actually stored)
    int inordered[11] = {};
    int index = 0;
    InorderTraversal(root, inordered, index);
    int length = index;

    // Task 5: Display inorder traversal
    cout << "========= Inorder Traversal =========\n";
    for (int i = 0; i < length; i++) {
        cout << inordered[i] << " ";
    }
    cout << "\n\n";

    // Task 2: Predecessor and Successor
    int key;
    cout << "Enter key: ";
    cin >> key;

    cout << "========= Predecessor & Successor =========\n";
    FindPredSucc(root, key);
    cout << "\n";

    // Tasks 3 & 4: Range Query
    int low, high;

    cout << "Enter lower bound: ";
    cin >> low;

    cout << "Enter upper bound: ";
    cin >> high;

    if (low > high) {
        cout << "Invalid range. Lower bound cannot be greater than upper bound." << endl;
        DeleteTree(root);
        return 0;
    }

    cout << "========= Range Query & Comparative Analysis =========\n";

    int recursiveComparisons = 0;
    cout << "Recursive Range Query Output: ";
    RangeQueryRecursive(root, low, high, recursiveComparisons);
    cout << "\nComparisons made: " << recursiveComparisons << endl;

    int iterativeComparisons = 0;
    cout << "Iterative Range Query Output: ";
    RangeQueryIterative(root, low, high, iterativeComparisons);
    cout << "\nComparisons made: " << iterativeComparisons << endl;

    DeleteTree(root);
    return 0;
}