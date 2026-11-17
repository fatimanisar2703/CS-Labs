#include <iostream>
using namespace std;

struct Node {
    int serviceID;
    int cost;
    Node* left;
    Node* right;
};

class BST {
public:
    Node* root;
    int count;
    BST() : root(0), count(0) {}

    // returns false if cost already exists (BST needs strict ordering)
    bool insert(int id, int cost) {
        Node* n = new Node;
        n->serviceID = id; n->cost = cost; n->left = n->right = 0;
        if (!root) { root = n; count++; return true; }
        Node* cur = root;
        while (true) {
            if (cost < cur->cost) {
                if (!cur->left) { cur->left = n; break; }
                cur = cur->left;
            } else if (cost > cur->cost) {
                if (!cur->right) { cur->right = n; break; }
                cur = cur->right;
            } else { delete n; return false; }
        }
        count++;
        return true;
    }
    void destroy(Node* n) {
        if (!n) return;
        destroy(n->left); destroy(n->right); delete n;
    }
    ~BST() { destroy(root); }
};

// Simple stack of node pointers (the "current path")
class NodeStack {
    Node** data;
    int topIdx;
public:
    NodeStack(int cap) : topIdx(-1) { data = new Node*[cap > 0 ? cap : 1]; }
    ~NodeStack() { delete[] data; }
    void push(Node* n) { data[++topIdx] = n; }
    void pop() { topIdx--; }
    int size() const { return topIdx + 1; }
    Node* at(int i) const { return data[i]; }
};

void printStack(const NodeStack& s) {
    for (int i = 0; i < s.size(); i++) {
        cout << "S" << s.at(i)->serviceID << "($" << s.at(i)->cost << ")";
        if (i + 1 < s.size()) cout << " -> ";
    }
}

// PART A
int pathsFound = 0;

// Extend a downward path that started at some node. 'sum' excludes 'node'.
void extendPath(Node* node, int sum, int B, NodeStack& path) {
    if (!node) return;
    int newSum = sum + node->cost;
    if (newSum > B) return;                  // prune: costs positive, can't come back down

    path.push(node);                         // choose
    if (newSum == B) {
        pathsFound++;
        cout << "  Path " << pathsFound << ": ";
        printStack(path);
        cout << "\n";
    } else {                                 // newSum < B: keep descending
        extendPath(node->left, newSum, B, path);
        extendPath(node->right, newSum, B, path);
    }
    path.pop();                              // un-choose (backtrack)
}

// Try every node of the tree as the starting node of a downward path
void findAllPaths(Node* node, int B, NodeStack& path) {
    if (!node) return;
    extendPath(node, 0, B, path);
    findAllPaths(node->left, B, path);
    findAllPaths(node->right, B, path);
}

// PART B
// In-order traversal gives nodes in ascending cost order (BST property).
void inorderFill(Node* n, Node** arr, int& idx) {
    if (!n) return;
    inorderFill(n->left, arr, idx);
    arr[idx++] = n;
    inorderFill(n->right, arr, idx);
}

int subsetsFound = 0;

// 'start' = index in the in-order sequence from which nodes may still be chosen.
// Every node after position i in in-order lies in node i's right subtree or in the
// right-part of an ancestor, so all of them have cost > arr[i]->cost.
void subsetSum(Node** arr, int total, int start, int sum, int B, NodeStack& chosen) {
    for (int i = start; i < total; i++) {
        // PRUNE: currentSum + node->cost > B  -> this node and every node that
        // follows it (the whole right side, all strictly greater) also exceed B.
        if (sum + arr[i]->cost > B) break;

        chosen.push(arr[i]);                 // choose
        if (sum + arr[i]->cost == B) {
            subsetsFound++;
            cout << "  Subset " << subsetsFound << ": { ";
            for (int k = 0; k < chosen.size(); k++)
                cout << "S" << chosen.at(k)->serviceID << "($" << chosen.at(k)->cost << ") ";
            cout << "}\n";
        } else {
            subsetSum(arr, total, i + 1, sum + arr[i]->cost, B, chosen);
        }
        chosen.pop();                        // un-choose (backtrack)
    }
}

int main() {
    int n;
    cout << "Enter number of microservices: ";
    cin >> n;

    BST tree;
    cout << "Enter serviceID and monthlyCost for each (positive, distinct costs):\n";
    for (int i = 0; i < n; i++) {
        int id, c;
        cout << "Service " << i + 1 << ": ";
        cin >> id >> c;
        if (c <= 0) { cout << "  Cost must be positive. Skipped.\n"; continue; }
        if (!tree.insert(id, c)) cout << "  Duplicate cost " << c << " ignored.\n";
    }

    int B;
    cout << "Enter target budget B: ";
    cin >> B;

    // ---- Part A ----
    cout << "\nPART A - Downward paths with total cost = " << B << ":\n";
    NodeStack path(tree.count);
    findAllPaths(tree.root, B, path);
    if (pathsFound == 0) cout << "  No path found.\n";

    // ---- Part B ----
    cout << "\nPART B - Subsets of services with total cost = " << B << ":\n";
    Node** sorted = new Node*[tree.count > 0 ? tree.count : 1];
    int idx = 0;
    inorderFill(tree.root, sorted, idx);
    NodeStack chosen(tree.count);
    subsetSum(sorted, idx, 0, 0, B, chosen);
    if (subsetsFound == 0) cout << "  No subset found.\n";

    delete[] sorted;
    return 0;
}