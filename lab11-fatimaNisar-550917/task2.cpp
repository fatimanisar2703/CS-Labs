
#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = NULL;
    }
};

class MinHeap {
public:
    Node* heap[100];
    int size;

    MinHeap() {
        size = 0;
    }

    void push(Node* node) {

        int i = size;
        heap[size] = node;
        size++;

        while (i > 0 && heap[(i - 1) / 2]->data > heap[i]->data) {

            Node* temp = heap[i];
            heap[i] = heap[(i - 1) / 2];
            heap[(i - 1) / 2] = temp;

            i = (i - 1) / 2;
        }
    }

    Node* pop() {

        Node* smallest = heap[0];

        heap[0] = heap[size - 1];
        size--;

        int i = 0;

        while (true) {

            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallestIndex = i;

            if (left < size && heap[left]->data < heap[smallestIndex]->data) {
                smallestIndex = left;
            }

            if (right < size && heap[right]->data < heap[smallestIndex]->data) {
                smallestIndex = right;
            }

            if (smallestIndex == i) {
                break;
            }

            Node* temp = heap[i];
            heap[i] = heap[smallestIndex];
            heap[smallestIndex] = temp;

            i = smallestIndex;
        }

        return smallest;
    }
};

Node* mergeLists(Node* lists[], int k) {

    MinHeap h;

    // Insert first node of every linked list
    for (int i = 0; i < k; i++) {
        if (lists[i] != NULL) {
            h.push(lists[i]);
        }
    }

    Node* head = NULL;
    Node* tail = NULL;

    while (h.size > 0) {

        Node* smallest = h.pop();

        Node* nextNode = smallest->next;

        if (head == NULL) {
            head = smallest;
            tail = smallest;
        }
        else {
            tail->next = smallest;
            tail = smallest;
        }

        if (nextNode != NULL) {
            h.push(nextNode);
        }
    }

    return head;
}

void printList(Node* head) {

    while (head != NULL) {
        cout << head->data << " ";
        head = head->next;
    }

    cout << endl;
}

int main() {

    int k;

    cout << "Enter number of linked lists: ";
    cin >> k;

    Node* lists[100];

    for (int i = 0; i < k; i++) {

        int n, value;

        cout << "Enter number of nodes in list " << i + 1 << ": ";
        cin >> n;

        lists[i] = NULL;
        Node* tail = NULL;

        cout << "Enter sorted elements: ";

        for (int j = 0; j < n; j++) {

            cin >> value;

            Node* newNode = new Node(value);

            if (lists[i] == NULL) {
                lists[i] = newNode;
                tail = newNode;
            }
            else {
                tail->next = newNode;
                tail = newNode;
            }
        }
    }

    Node* result = mergeLists(lists, k);

    cout << "\nMerged sorted linked list: ";
    printList(result);

    return 0;
}
