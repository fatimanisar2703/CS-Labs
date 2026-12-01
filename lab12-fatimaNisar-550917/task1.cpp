#include <iostream>
using namespace std;

struct Node
{
    int data, height;
    Node *left, *right;
};

class AVL
{
public:

    int height(Node* n)
    {
        if (n == NULL)
            return 0;
        return n->height;
    }

    int max(int a, int b)
    {
        return (a > b) ? a : b;
    }

    int balance(Node* n)
    {
        if (n == NULL)
            return 0;
        return height(n->left) - height(n->right);
    }

    Node* rightRotate(Node* y)
    {
        Node* x = y->left;
        Node* t = x->right;

        x->right = y;
        y->left = t;

        y->height = 1 + max(height(y->left), height(y->right));
        x->height = 1 + max(height(x->left), height(x->right));

        return x;
    }

    Node* leftRotate(Node* x)
    {
        Node* y = x->right;
        Node* t = y->left;

        y->left = x;
        x->right = t;

        x->height = 1 + max(height(x->left), height(x->right));
        y->height = 1 + max(height(y->left), height(y->right));

        return y;
    }

    Node* insert(Node* root, int value)
    {
        if (root == NULL)
        {
            Node* n = new Node{value, 1, NULL, NULL};
            return n;
        }

        if (value < root->data)
            root->left = insert(root->left, value);
        else if (value > root->data)
            root->right = insert(root->right, value);
        else
            return root;

        root->height = 1 + max(height(root->left), height(root->right));

        int b = balance(root);

        if (b > 1 && value < root->left->data)
            return rightRotate(root);

        if (b < -1 && value > root->right->data)
            return leftRotate(root);

        if (b > 1 && value > root->left->data)
        {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (b < -1 && value < root->right->data)
        {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    Node* minNode(Node* root)
    {
        while (root->left != NULL)
            root = root->left;
        return root;
    }

    Node* deleteNode(Node* root, int value)
    {
        if (root == NULL)
            return root;

        if (value < root->data)
            root->left = deleteNode(root->left, value);
        else if (value > root->data)
            root->right = deleteNode(root->right, value);
        else
        {
            if (root->left == NULL || root->right == NULL)
            {
                Node* temp = root->left ? root->left : root->right;
                delete root;
                return temp;
            }

            Node* temp = minNode(root->right);
            root->data = temp->data;
            root->right = deleteNode(root->right, temp->data);
        }

        if (root == NULL)
            return root;

        root->height = 1 + max(height(root->left), height(root->right));

        int b = balance(root);

        if (b > 1 && balance(root->left) >= 0)
            return rightRotate(root);

        if (b > 1 && balance(root->left) < 0)
        {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (b < -1 && balance(root->right) <= 0)
            return leftRotate(root);

        if (b < -1 && balance(root->right) > 0)
        {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    // Print tree sideways
    void print(Node* root, int space = 0)
    {
        if (root == NULL)
            return;

        space += 5;
        print(root->right, space);

        cout << endl;
        for (int i = 5; i < space; i++)
            cout << " ";

        cout << root->data << endl;

        print(root->left, space);
    }

    // Print top K using reverse or normal inorder traversal
    void topK(Node* root, int& k, int choice, bool deleting)
    {
        if (root == NULL || k == 0)
            return;

        if (choice == 1) // Maximum
            topK(root->right, k, choice, deleting);
        else
            topK(root->left, k, choice, deleting);

        if (k > 0)
        {
            cout << root->data << " ";
            k--;

            if (deleting)
            {
                // Deletion is handled separately in main
            }
        }

        if (choice == 1)
            topK(root->left, k, choice, deleting);
        else
            topK(root->right, k, choice, deleting);
    }
};

int main()
{
    AVL tree;
    Node* root = NULL;

    int n, value, k, choice;

    cout << "Enter number of elements: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "Enter value: ";
        cin >> value;

        root = tree.insert(root, value);

        cout << "\nTree after insertion:\n";
        tree.print(root);
        cout << endl;
    }

    cout << "\nChoose criterion:\n";
    cout << "1. Maximum\n2. Minimum\n";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice!";
        return 0;
    }

    cout << "Enter K: ";
    cin >> k;

    if (k <= 0 || k > n)
    {
        cout << "Invalid K!";
        return 0;
    }

    cout << "\nTop K elements: ";
    int temp = k;
    tree.topK(root, temp, choice, false);

    cout << "\n\nDeleting top K elements:\n";

    for (int i = 0; i < k; i++)
    {
        int tempK = 1;
        cout << "Deleting: ";
        tree.topK(root, tempK, choice, false);

        // Find the current maximum or minimum
        Node* current = root;

        if (choice == 1)
        {
            while (current->right != NULL)
                current = current->right;
        }
        else
        {
            while (current->left != NULL)
                current = current->left;
        }

        value = current->data;
        root = tree.deleteNode(root, value);

        cout << "\nTree after deletion:\n";
        tree.print(root);
        cout << endl;
    }

    return 0;
}