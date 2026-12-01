#include <iostream>
#include <string>
using namespace std;

class HuffNode {
public:
    char myChar;
    int myFrequency;
    HuffNode* myLeft;
    HuffNode* myRight;

    HuffNode(char c, int f) {
        myChar = c;
        myFrequency = f;
        myLeft = NULL;
        myRight = NULL;
    }
};

class MinQueue {
public:
    HuffNode* heap[200];
    int size;

    MinQueue() {
        size = 0;
    }

    void push(HuffNode* node) {

        int i = size;
        heap[size] = node;
        size++;

        while (i > 0 && heap[(i - 1) / 2]->myFrequency > heap[i]->myFrequency) {

            HuffNode* temp = heap[i];
            heap[i] = heap[(i - 1) / 2];
            heap[(i - 1) / 2] = temp;

            i = (i - 1) / 2;
        }
    }

    HuffNode* pop() {

        HuffNode* smallest = heap[0];

        heap[0] = heap[size - 1];
        size--;

        int i = 0;

        while (true) {

            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallestIndex = i;

            if (left < size && heap[left]->myFrequency < heap[smallestIndex]->myFrequency) {
                smallestIndex = left;
            }

            if (right < size && heap[right]->myFrequency < heap[smallestIndex]->myFrequency) {
                smallestIndex = right;
            }

            if (smallestIndex == i) {
                break;
            }

            HuffNode* temp = heap[i];
            heap[i] = heap[smallestIndex];
            heap[smallestIndex] = temp;

            i = smallestIndex;
        }

        return smallest;
    }
};

HuffNode* buildTree(MinQueue& q) {

    while (q.size > 1) {

        HuffNode* left = q.pop();
        HuffNode* right = q.pop();

        HuffNode* parent = new HuffNode(
            '\0', left->myFrequency + right->myFrequency
        );

        parent->myLeft = left;
        parent->myRight = right;

        q.push(parent);
    }

    return q.pop();
}

void printCodes(HuffNode* root, string code) {

    if (root == NULL) {
        return;
    }

    if (root->myLeft == NULL && root->myRight == NULL) {
        cout << root->myChar << " : " << code << endl;
        return;
    }

    printCodes(root->myLeft, code + "0");
    printCodes(root->myRight, code + "1");
}

int main() {

    string s;
    int f[100];

    cout << "Enter string: ";
    getline(cin, s);

    // Calculate frequencies
    for (int i = 0; i < s.length(); i++) {

        int count = 0;

        for (int j = 0; j < s.length(); j++) {
            if (s[i] == s[j]) {
                count++;
            }
        }

        f[i] = count;
    }

    MinQueue q;

    cout << "\nFrequencies:\n";

    for (int i = 0; i < s.length(); i++) {

        cout << s[i] << " : " << f[i] << endl;

        bool found = false;

        for (int j = 0; j < i; j++) {
            if (s[i] == s[j]) {
                found = true;
                break;
            }
        }

        if (!found) {
            q.push(new HuffNode(s[i], f[i]));
        }
    }

    if (q.size == 0) {
        cout << "Empty string!";
        return 0;
    }

    HuffNode* root = buildTree(q);

    cout << "\nHuffman Codes (Preorder):\n";

    if (root->myLeft == NULL && root->myRight == NULL) {
        cout << root->myChar << " : 0" << endl;
    }
    else {
        printCodes(root, "");
    }

    return 0;
}
